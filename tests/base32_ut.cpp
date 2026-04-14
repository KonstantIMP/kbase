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
        Coding { "", "" },
        Coding { "Hello", "JBSWY3DP" },
        Coding { "Hello\n", "JBSWY3DPBI======" },
        Coding { "Lorem Ipsum", "JRXXEZLNEBEXA43VNU======" },
        Coding { "Hello, my name is KonstantIMP!", "JBSWY3DPFQQG26JANZQW2ZJANFZSAS3PNZZXIYLOOREU2UBB" },
        Coding { "https://www.google.com/?client=safari", "NB2HI4DTHIXS653XO4XGO33PM5WGKLTDN5WS6P3DNRUWK3TUHVZWCZTBOJUQ====" },
        Coding {
            "Man is distinguished, not only by his reason, but by this singular passion from other animals, which is a lust of the mind, that by a perseverance of delight in the continued and indefatigable generation of knowledge, exceeds the short vehemence of any carnal pleasure."
            , "JVQW4IDJOMQGI2LTORUW4Z3VNFZWQZLEFQQG433UEBXW43DZEBRHSIDINFZSA4TFMFZW63RMEBRHK5BAMJ4SA5DINFZSA43JNZTXK3DBOIQHAYLTONUW63RAMZZG63JAN52GQZLSEBQW42LNMFWHGLBAO5UGSY3IEBUXGIDBEBWHK43UEBXWMIDUNBSSA3LJNZSCYIDUNBQXIIDCPEQGCIDQMVZHGZLWMVZGC3TDMUQG6ZRAMRSWY2LHNB2CA2LOEB2GQZJAMNXW45DJNZ2WKZBAMFXGIIDJNZSGKZTBORUWOYLCNRSSAZ3FNZSXEYLUNFXW4IDPMYQGW3TPO5WGKZDHMUWCAZLYMNSWKZDTEB2GQZJAONUG64TUEB3GK2DFNVSW4Y3FEBXWMIDBNZ4SAY3BOJXGC3BAOBWGKYLTOVZGKLQ="
        },

        Coding { "light w", "NRUWO2DUEB3Q====" },
        Coding { "light wo", "NRUWO2DUEB3W6===" },
        Coding { "light wor", "NRUWO2DUEB3W64Q=" }
    )
);


class Base32HEXCodingTestFixture : public CodingTestFixture {};


TEST_P(Base32HEXCodingTestFixture, Base32HEXEncoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.encoded_value, kimp::Base32HEX::encode(coding.value));
}


TEST_P(Base32HEXCodingTestFixture, Base32HEXDecoding) {
    Coding coding = GetParam();
    ASSERT_EQ(coding.value, kimp::Base32HEX::decode_string(coding.encoded_value));
}


INSTANTIATE_TEST_SUITE_P(
    Base32HEXTests,
    Base32HEXCodingTestFixture,
    ::testing::Values(
        Coding { "", "" },
        Coding { "Hello", "91IMOR3F" },
        Coding { "Hello\n", "91IMOR3F18======" },
        Coding { "Lorem Ipsum", "9HNN4PBD414N0SRLDK======" },
        Coding { "Hello, my name is KonstantIMP!", "91IMOR3F5GG6QU90DPGMQP90D5PI0IRFDPPN8OBEEH4KQK11" },
        Coding { "https://www.google.com/?client=safari", "D1Q78S3J78NIUTRNESN6ERRFCTM6ABJ3DTMIUFR3DHKMARJK7LPM2PJ1E9KG====" },
        Coding {
            "Man is distinguished, not only by his reason, but by this singular passion from other animals, which is a lust of the mind, that by a perseverance of delight in the continued and indefatigable generation of knowledge, exceeds the short vehemence of any carnal pleasure."
            , "9LGMS839ECG68QBJEHKMSPRLD5PMGPB45GG6SRRK41NMSR3P41H7I838D5PI0SJ5C5PMURHC41H7AT10C9SI0T38D5PI0SR9DPJNAR31E8G70OBJEDKMURH0CPP6UR90DTQ6GPBI41GMSQBDC5M76B10ETK6IOR841KN683141M7ASRK41NMC83KD1II0RB9DPI2O83KD1GN8832F4G6283GCLP76PBMCLP62RJ3CKG6UPH0CHIMOQB7D1Q20QBE41Q6GP90CDNMST39DPQMAP10C5N68839DPI6APJ1EHKMEOB2DHII0PR5DPIN4OBKD5NMS83FCOG6MRJFETM6AP37CKM20PBOCDIMAP3J41Q6GP90EDK6USJK41R6AQ35DLIMSOR541NMC831DPSI0OR1E9N62R10E1M6AOBJELP6ABG="
        },

        Coding { "light w", "DHKMEQ3K41RG====" },
        Coding { "light wo", "DHKMEQ3K41RMU===" },
        Coding { "light wor", "DHKMEQ3K41RMUSG=" }
    )
);
