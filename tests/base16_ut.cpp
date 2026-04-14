#include "./fixture.hpp"


class Base16CodingTestFixture : public CodingTestFixture {};


TEST_P(Base16CodingTestFixture, Base16Encoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.encoded_value, kimp::Base16::encode(coding.value));
}


TEST_P(Base16CodingTestFixture, Base16Decoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.value, kimp::Base16::decode_string(coding.encoded_value));
}


INSTANTIATE_TEST_SUITE_P(
    Base16Tests,
    Base16CodingTestFixture,
    ::testing::Values(
        Coding { "", "" },
        Coding { "Hello", "48656C6C6F" },
        Coding { "Hello\n", "48656C6C6F0A" },
        Coding { "Lorem Ipsum", "4C6F72656D20497073756D" },
        Coding { "Hello, my name is KonstantIMP!", "48656C6C6F2C206D79206E616D65206973204B6F6E7374616E74494D5021" },
        Coding { "https://www.google.com/?client=safari", "68747470733A2F2F7777772E676F6F676C652E636F6D2F3F636C69656E743D736166617269" },
        Coding {
            "Man is distinguished, not only by his reason, but by this singular passion from other animals, which is a lust of the mind, that by a perseverance of delight in the continued and indefatigable generation of knowledge, exceeds the short vehemence of any carnal pleasure."
            , "4D616E2069732064697374696E677569736865642C206E6F74206F6E6C792062792068697320726561736F6E2C2062757420627920746869732073696E67756C61722070617373696F6E2066726F6D206F7468657220616E696D616C732C2077686963682069732061206C757374206F6620746865206D696E642C20746861742062792061207065727365766572616E6365206F662064656C6967687420696E2074686520636F6E74696E75656420616E6420696E6465666174696761626C652067656E65726174696F6E206F66206B6E6F776C656467652C2065786365656473207468652073686F727420766568656D656E6365206F6620616E79206361726E616C20706C6561737572652E"
        },

        Coding { "light w", "6C696768742077" },
        Coding { "light wo", "6C6967687420776F" },
        Coding { "light wor", "6C6967687420776F72" }
    )
);
