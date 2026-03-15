#pragma once

#include "concurrentqueue.h"
#include "graph.h"
#include "status_log.h"
#include "types.h"

#include <atomic>
#include <thread>
#include <vector>

static constexpr std::size_t BATCH_SIZE = 32;

class TopologicalOrdering {
public:
  const Graph &graph;

  TopologicalOrdering(const Graph &graph) : graph(graph) {}

  std::vector<Vertex> run(const int numThreads = 1) noexcept {
    StatusLog log("Computing a topological ordering");
    const std::size_t n = graph.numVertices();

    std::vector<std::atomic<uint32_t>> indegree(n);
    for (auto &x : indegree)
      x.store(0, std::memory_order_relaxed);

    graph.doForAllEdges([&](Vertex, Vertex v, Weight) {
      indegree[v].fetch_add(1, std::memory_order_relaxed);
    });

    moodycamel::ConcurrentQueue<Vertex> q;

    for (Vertex v = 0; v < n; ++v)
      if (indegree[v].load(std::memory_order_relaxed) == 0)
        q.enqueue(v);

    std::vector<std::size_t> position(n);
    std::atomic<std::size_t> next_pos{0};
    std::atomic<std::size_t> remaining{n};

    auto worker = [&]() {
      Vertex read_batch[BATCH_SIZE];
      Vertex write_batch[BATCH_SIZE];
      size_t write_batch_count = 0;

      while (remaining.load(std::memory_order_acquire) > 0) {

        size_t count = q.try_dequeue_bulk(read_batch, BATCH_SIZE);
        if (count == 0) {
          std::this_thread::yield();
          continue;
        }

        for (size_t i = 0; i < count; ++i) {
          Vertex u = read_batch[i];

          std::size_t pos = next_pos.fetch_add(1, std::memory_order_relaxed);

          position[u] = pos;
          remaining.fetch_sub(1, std::memory_order_release);

          graph.relaxAllEdges(u, [&](Vertex, Vertex v, Weight) {
            if (indegree[v].fetch_sub(1, std::memory_order_acq_rel) == 1) {
              write_batch[write_batch_count++] = v;

              if (write_batch_count == BATCH_SIZE) {
                q.enqueue_bulk(write_batch, write_batch_count);
                write_batch_count = 0;
              }
            }
          });
        }

        if (write_batch_count) {
          q.enqueue_bulk(write_batch, write_batch_count);
          write_batch_count = 0;
        }
      }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < numThreads; ++i)
      threads.emplace_back(worker);

    for (auto &t : threads)
      t.join();

    // assemble final order
    std::vector<Vertex> order(n);
    for (Vertex v = 0; v < n; ++v)
      order[position[v]] = v;

    return order;
  }

  bool verify(const std::vector<Vertex> &order) const noexcept {
    const std::size_t n = graph.numVertices();

    if (order.size() != n)
      return false;

    std::vector<size_t> position(n);

    for (size_t i = 0; i < n; ++i)
      position[order[i]] = i;

    bool valid = true;

    graph.doForAllEdges([&](Vertex u, Vertex v, Weight) {
      if (position[u] >= position[v])
        valid = false;
    });

    return valid;
  }
};
