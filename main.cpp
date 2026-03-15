/*
 * Licensed under MIT License.
 * Author: Patrick Steil
 */

#include <stdlib.h>

#include <cstdlib>
#include <iostream>
#include <numeric>
#include <thread>
#include <utility>

#include "cmdparser.hpp"
#include "graph.h"
#include "topologicalordering.h"

void configure_parser(cli::Parser &parser) {
  parser.set_required<std::string>("i", "input_graph", "Input graph file.");
  parser.set_optional<int>("t", "num_threads",
                           std::thread::hardware_concurrency(),
                           "Number of threads to use.");
  parser.set_optional<bool>("s", "show_stats", false, "Show statistics.");
};

int main(int argc, char *argv[]) {
  cli::Parser parser(argc, argv, "Parallel Topological Ordering.");
  configure_parser(parser);
  parser.run_and_exit_if_error();

  const std::string inputFileName = parser.get<std::string>("i");
  const int numThreads = parser.get<int>("t");
  const bool showstats = parser.get<bool>("s");

  Graph g;
  g.readDimacs(inputFileName);

  if (showstats) {
    g.showStats();
  }

  TopologicalOrdering order(g);
  auto topoOrder = order.run(numThreads);

  if (!order.verify(topoOrder)) {
    std::cout << "Topological Ordering is not valid!\n";
  }
  return 0;
}
