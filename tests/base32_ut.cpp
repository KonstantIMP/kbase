#include "./fixture.hpp"


class Base32CodingTestFixture : public CodingTestFixture {};


TEST_P(Base32CodingTestFixture, Base32Encoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.encoded_value, kimp::Base32::encode(coding.value));
}


TEST_P(Base32CodingTestFixture, Base32Decoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.value, kimp::Base32::decode_string(coding.encoded_value));
}


INSTANTIATE_TEST_SUITE_P(
    Base32Tests,
    Base32CodingTestFixture,
    ::testing::Values(
        Coding { "", "" }
    )
);

