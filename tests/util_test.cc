#include <gtest/gtest.h>
#include <glog/logging.h>
#include <gflags/gflags.h>
#include <gtest/gtest.h>

#include "util.h"

using bsdsensors::BitsToByte;
using bsdsensors::BitsFromByte;

TEST(UtilTest, BitsToByteFull) {
    EXPECT_EQ(BitsToByte({7, 0}, 0x00, 0xFF), 0xFF);
    EXPECT_EQ(BitsToByte({7, 0}, 0xFF, 0x00), 0x00);
}

TEST(UtilTest, BitsToByteOneBit) {
    EXPECT_EQ(BitsToByte({0}, 0x00, 0x1), 0x01);
    EXPECT_EQ(BitsToByte({0}, 0xFF, 0x0), 0xFE);

    EXPECT_EQ(BitsToByte({7}, 0x00, 0x1), 0x80);
    EXPECT_EQ(BitsToByte({7}, 0xFF, 0x0), 0x7F);
}

TEST(UtilTest, BitsToByteBits) {
    EXPECT_EQ(BitsToByte({2, 0}, 0x40, 0x02), 0x42);

    EXPECT_EQ(BitsToByte({3, 0}, 0xFF, 0x00), 0xF0);
    EXPECT_EQ(BitsToByte({3, 0}, 0x00, 0xFF), 0x0F);

    EXPECT_EQ(BitsToByte({7, 4}, 0xFF, 0x00), 0x0F);
    EXPECT_EQ(BitsToByte({7, 4}, 0x00, 0xFF), 0xF0);
}

TEST(UtilTest, BitsFromByteFull) {
    EXPECT_EQ(BitsFromByte({7, 0}, 0x00), 0x00);
    EXPECT_EQ(BitsFromByte({7, 0}, 0xFF), 0xFF);
}

TEST(UtilTest, BitsFromByteOneBit) {
    EXPECT_EQ(BitsFromByte({0}, 0x00), 0x0);
    EXPECT_EQ(BitsFromByte({0}, 0xFF), 0x1);

    EXPECT_EQ(BitsFromByte({7}, 0x00), 0x0);
    EXPECT_EQ(BitsFromByte({7}, 0xFF), 0x1);
}

TEST(UtilTest, BitsFromByteBits) {
    EXPECT_EQ(BitsFromByte({3, 0}, 0xFF), 0xF);
    EXPECT_EQ(BitsFromByte({3, 0}, 0x00), 0x0);

    EXPECT_EQ(BitsFromByte({7, 4}, 0xFF), 0xF);
    EXPECT_EQ(BitsFromByte({7, 4}, 0x00), 0x0);

    EXPECT_EQ(BitsFromByte({5, 2}, 0xFF), 0xF);
    EXPECT_EQ(BitsFromByte({5, 2}, 0x00), 0x0);

    EXPECT_EQ(BitsFromByte({3, 0}, 0xA5), 0x5);
    EXPECT_EQ(BitsFromByte({3, 0}, 0x5A), 0xA);

    EXPECT_EQ(BitsFromByte({7, 4}, 0xA5), 0xA);
    EXPECT_EQ(BitsFromByte({7, 4}, 0x5A), 0x5);

    EXPECT_EQ(BitsFromByte({5, 2}, 0xA5), 0x9);
    EXPECT_EQ(BitsFromByte({5, 2}, 0x5A), 0x6);
}
