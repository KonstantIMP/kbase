#include "./fixture.hpp"


class Base64CodingTestFixture : public CodingTestFixture {};


TEST_P(Base64CodingTestFixture, Base64Encoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.encoded_value, kimp::Base64::encode(coding.value));
}


TEST_P(Base64CodingTestFixture, Base64Decoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.value, kimp::Base64::decode_string(coding.encoded_value));
}


INSTANTIATE_TEST_SUITE_P(
    Base64Tests,
    Base64CodingTestFixture,
    ::testing::Values(
        Coding { "", "" },
        Coding { "Hello", "SGVsbG8=" },
        Coding { "Hello\n", "SGVsbG8K" },
        Coding { "Lorem Ipsum", "TG9yZW0gSXBzdW0=" },
        Coding { "Hello, my name is KonstantIMP!", "SGVsbG8sIG15IG5hbWUgaXMgS29uc3RhbnRJTVAh" },
        Coding { "https://www.google.com/?client=safari", "aHR0cHM6Ly93d3cuZ29vZ2xlLmNvbS8/Y2xpZW50PXNhZmFyaQ==" },
        Coding { 
            "Man is distinguished, not only by his reason, but by this singular passion from other animals, which is a lust of the mind, that by a perseverance of delight in the continued and indefatigable generation of knowledge, exceeds the short vehemence of any carnal pleasure."
            , "TWFuIGlzIGRpc3Rpbmd1aXNoZWQsIG5vdCBvbmx5IGJ5IGhpcyByZWFzb24sIGJ1dCBieSB0aGlzIHNpbmd1bGFyIHBhc3Npb24gZnJvbSBvdGhlciBhbmltYWxzLCB3aGljaCBpcyBhIGx1c3Qgb2YgdGhlIG1pbmQsIHRoYXQgYnkgYSBwZXJzZXZlcmFuY2Ugb2YgZGVsaWdodCBpbiB0aGUgY29udGludWVkIGFuZCBpbmRlZmF0aWdhYmxlIGdlbmVyYXRpb24gb2Yga25vd2xlZGdlLCBleGNlZWRzIHRoZSBzaG9ydCB2ZWhlbWVuY2Ugb2YgYW55IGNhcm5hbCBwbGVhc3VyZS4="
        },

        Coding { "light w", "bGlnaHQgdw==" },
        Coding { "light wo", "bGlnaHQgd28=" },
        Coding { "light wor", "bGlnaHQgd29y" }
    )
);


class Base64NoPaddingCodingTestFixture : public CodingTestFixture {};


TEST_P(Base64NoPaddingCodingTestFixture, Base64NoPaddingEncoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.encoded_value, kimp::Base64NoPadding::encode(coding.value));
}


TEST_P(Base64NoPaddingCodingTestFixture, Base64NoPaddingDecoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.value, kimp::Base64NoPadding::decode_string(coding.encoded_value));
}


INSTANTIATE_TEST_SUITE_P(
    Base64NoPaddingTests,
    Base64NoPaddingCodingTestFixture,
    ::testing::Values(
        Coding { "light w", "bGlnaHQgdw" },
        Coding { "light wo", "bGlnaHQgd28" },
        Coding { "light wor", "bGlnaHQgd29y" }
    )
);


class Base64URLCodingTestFixture : public CodingTestFixture {};


TEST_P(Base64URLCodingTestFixture, Base64URLEncoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.encoded_value, kimp::Base64URL::encode(coding.value));
}


TEST_P(Base64URLCodingTestFixture, Base64URLDecoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.value, kimp::Base64URL::decode_string(coding.encoded_value));
}


INSTANTIATE_TEST_SUITE_P(
    Base64URLTests,
    Base64URLCodingTestFixture,
    ::testing::Values(
        Coding { "", "" },
        Coding { "Hello", "SGVsbG8" },
        Coding { "Hello\n", "SGVsbG8K" },
        Coding { "Lorem Ipsum", "TG9yZW0gSXBzdW0" },
        Coding { "Hello, my name is KonstantIMP!", "SGVsbG8sIG15IG5hbWUgaXMgS29uc3RhbnRJTVAh" },
        Coding { "https://www.google.com/?client=safari", "aHR0cHM6Ly93d3cuZ29vZ2xlLmNvbS8_Y2xpZW50PXNhZmFyaQ" },
        Coding { 
            "Man is distinguished, not only by his reason, but by this singular passion from other animals, which is a lust of the mind, that by a perseverance of delight in the continued and indefatigable generation of knowledge, exceeds the short vehemence of any carnal pleasure."
            , "TWFuIGlzIGRpc3Rpbmd1aXNoZWQsIG5vdCBvbmx5IGJ5IGhpcyByZWFzb24sIGJ1dCBieSB0aGlzIHNpbmd1bGFyIHBhc3Npb24gZnJvbSBvdGhlciBhbmltYWxzLCB3aGljaCBpcyBhIGx1c3Qgb2YgdGhlIG1pbmQsIHRoYXQgYnkgYSBwZXJzZXZlcmFuY2Ugb2YgZGVsaWdodCBpbiB0aGUgY29udGludWVkIGFuZCBpbmRlZmF0aWdhYmxlIGdlbmVyYXRpb24gb2Yga25vd2xlZGdlLCBleGNlZWRzIHRoZSBzaG9ydCB2ZWhlbWVuY2Ugb2YgYW55IGNhcm5hbCBwbGVhc3VyZS4"
        }
    )
);

