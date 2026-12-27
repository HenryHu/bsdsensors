#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <gflags/gflags.h>

#include "banked_io.h"
#include "address.h"
#include "mock_port_io.h"

namespace bsdsensors {
namespace {

using ::testing::Return;
using ::testing::_;
using ::testing::DoAll;
using ::testing::SetArgPointee;
using ::testing::InSequence;

constexpr PortAddress kAddrPort = 0x80; 
constexpr PortAddress kDataPort = 0x81; 
constexpr PortAddress kPagePort = 0x82;
constexpr PortAddress kIndexPort = 0x83;
constexpr int kBankSelectAddr = 0x01;
const BankedAddress kBankSelect = {0x00, kBankSelectAddr};

constexpr int kBank = 0x03;
constexpr int kBank2 = 0x06;
constexpr int kAddress = 0x04;
constexpr int kAddress2 = 0x05;
constexpr uint8_t kValue = 0x5A;
constexpr uint8_t kReadyValue = 0xFF;

class BankedIOTest : public ::testing::Test {
  protected:
    void SetUp() override {
        io = CreateBasicBankedIO(kAddrPort, kDataPort, kBankSelect, &port_io);
        ASSERT_TRUE(io->Init().ok());
    }

    MockPortIO port_io;
    std::unique_ptr<BankedIO> io;
};

TEST_F(BankedIOTest, ReadByteFull) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));
    uint8_t data;
    EXPECT_TRUE(io->ReadByte({kBank, kAddress}, &data).ok());
    EXPECT_EQ(data, kValue);
}

TEST_F(BankedIOTest, ReadBytePartialLower) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));
    uint8_t data;
    EXPECT_TRUE(io->ReadByte({kBank, kAddress, {3, 0}}, &data).ok());
    EXPECT_EQ(data, kValue & 0x0F);
}

TEST_F(BankedIOTest, ReadBytePartialUpper) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));
    uint8_t data;
    EXPECT_TRUE(io->ReadByte({kBank, kAddress, {7, 4}}, &data).ok());
    EXPECT_EQ(data, (kValue & 0xF0) >> 4);
}

TEST_F(BankedIOTest, WriteByteFull) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kValue))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte({kBank, kAddress}, kValue).ok());
}

TEST_F(BankedIOTest, WriteBytePartialLower) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kValue | 0xF))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte({kBank, kAddress, {3, 0}}, 0xF).ok());
}

TEST_F(BankedIOTest, WriteBytePartialUpper) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kValue | 0xF0))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte({kBank, kAddress, {7, 4}}, 0xF).ok());
}

TEST_F(BankedIOTest, WriteBytePartialMultiSameByte) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0x00),
                    Return(OkStatus())));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, 0x80))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0x80),
                    Return(OkStatus())));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, 0xA0))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte(
                {kBank, kAddress, {7},
                {kBank, kAddress, {5}}}, 0x3).ok());
}

TEST_F(BankedIOTest, WriteBytePartialMultiTwoBytes) {
    InSequence s;
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0xF0),
                    Return(OkStatus())));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, 0xF8))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank2))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress2))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0xF0),
                    Return(OkStatus())));

    EXPECT_CALL(port_io, WriteByte(kAddrPort, kBankSelectAddr))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, kBank2))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kAddrPort, kAddress2))
        .WillOnce(Return(OkStatus()));
    EXPECT_CALL(port_io, WriteByte(kDataPort, 0xF2))
        .WillOnce(Return(OkStatus()));

    EXPECT_TRUE(io->WriteByte(
                {kBank, kAddress, {3},
                {kBank2, kAddress2, {1}}}, 0x3).ok());
}

class ECSpaceBankedIOTest : public ::testing::Test {
  protected:
    void SetUp() override {
        io = CreateECSpaceBankedIO(kPagePort, kIndexPort, kDataPort, &port_io);
        ASSERT_TRUE(io->Init().ok());
    }

    MockPortIO port_io;
    std::unique_ptr<BankedIO> io;
};

TEST_F(ECSpaceBankedIOTest, ReadByteFull) {
    InSequence s;
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));
    uint8_t data;
    EXPECT_TRUE(io->ReadByte({kBank, kAddress}, &data).ok());
    EXPECT_EQ(data, kValue);
}

TEST_F(ECSpaceBankedIOTest, ReadBytePartialLower) {
    InSequence s;
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));
    uint8_t data;
    EXPECT_TRUE(io->ReadByte({kBank, kAddress, {3, 0}}, &data).ok());
    EXPECT_EQ(data, kValue & 0x0F);
}

TEST_F(ECSpaceBankedIOTest, ReadBytePartialUpper) {
    InSequence s;
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));
    uint8_t data;
    EXPECT_TRUE(io->ReadByte({kBank, kAddress, {7, 4}}, &data).ok());
    EXPECT_EQ(data, (kValue & 0xF0) >> 4);
}

TEST_F(ECSpaceBankedIOTest, ReadWordFull) {
    InSequence s;
    // Read byte 1
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0x5A),
                    Return(OkStatus())));

    // Read byte 2
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank2))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress2))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0xA5),
                    Return(OkStatus())));

    uint16_t data;
    EXPECT_TRUE(io->ReadWord(
                {kBank, kAddress, {},
                {kBank2, kAddress2, {}}}, &data).ok());
    EXPECT_EQ(data, 0x5AA5);
}

TEST_F(ECSpaceBankedIOTest, WriteByteFull) {
    InSequence s;
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, kValue))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte({kBank, kAddress}, kValue).ok());
}

TEST_F(ECSpaceBankedIOTest, WriteBytePartialLower) {
    InSequence s;
    // Read old value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));

    // Write new value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, kValue | 0xF))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte({kBank, kAddress, {3, 0}}, 0xF).ok());
}

TEST_F(ECSpaceBankedIOTest, WriteBytePartialUpper) {
    InSequence s;
    // Read old value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kValue),
                    Return(OkStatus())));

    // Write new value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, kValue | 0xF0))
        .WillOnce(Return(OkStatus()));
    EXPECT_TRUE(io->WriteByte({kBank, kAddress, {7, 4}}, 0xF).ok());
}

TEST_F(ECSpaceBankedIOTest, WriteBytePartialMultiSameByte) {
    InSequence s;
    // Read old value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0x00),
                    Return(OkStatus())));

    // Write new value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, 0x80))
        .WillOnce(Return(OkStatus()));

    // Read new value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0x80),
                    Return(OkStatus())));

    // Write newer value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, 0xA0))
        .WillOnce(Return(OkStatus()));

    EXPECT_TRUE(io->WriteByte(
                {kBank, kAddress, {7},
                {kBank, kAddress, {5}}}, 0x3).ok());
}

TEST_F(ECSpaceBankedIOTest, WriteBytePartialMultiTwoBytes) {
    InSequence s;
    // Read old value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0xF0),
                    Return(OkStatus())));

    // Write new value
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, 0xF8))
        .WillOnce(Return(OkStatus()));

    // Read old value, byte 2
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank2))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress2))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kDataPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(0xF0),
                    Return(OkStatus())));

    // Write new value, byte 2
    EXPECT_CALL(port_io, ReadByte(kPagePort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kPagePort, kBank2))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, ReadByte(kIndexPort, _))
        .WillOnce(DoAll(SetArgPointee<1>(kReadyValue),
                    Return(OkStatus())));
    EXPECT_CALL(port_io, WriteByte(kIndexPort, kAddress2))
        .WillOnce(Return(OkStatus()));

    EXPECT_CALL(port_io, WriteByte(kDataPort, 0xF2))
        .WillOnce(Return(OkStatus()));

    EXPECT_TRUE(io->WriteByte(
                {kBank, kAddress, {3},
                {kBank2, kAddress2, {1}}}, 0x3).ok());
}

}
}
