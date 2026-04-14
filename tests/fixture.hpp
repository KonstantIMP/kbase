#pragma once

#include <gtest/gtest.h>
#include <kimp/base.hpp>

#include <string>

struct Coding {
    std::string value;
    std::string encoded_value;
};

class CodingTestFixture : public ::testing::TestWithParam<Coding> {};

