#include <gtest/gtest.h>

#include <analyzer/analyzer.hpp>

#include <filesystem>
#include <iterator>

TEST(SampleSuite, Sample) {
  const char* argv[] = {"", CXXAT_SAMPLE_SOURCE, "--"};

  ASSERT_EQ(cxxa::Run(std::size(argv), argv), 0);
}
