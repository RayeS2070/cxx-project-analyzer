#include <gtest/gtest.h>

#include <analyzer/analyzer.hpp>

#include <iterator>

TEST(SampleSuite, Sample) {
  const char* argv[] = {
      "", CXXAT_SAMPLE_SOURCE,
      "-extra-arg=-I/usr/lib/gcc/x86_64-pc-linux-gnu/15.2.1/include", "--"};

  ASSERT_EQ(cxxa::Run(argv), 0);
}
