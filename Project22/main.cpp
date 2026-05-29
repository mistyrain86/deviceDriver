#include "gmock/gmock.h"
#include "device_driver.h"

using namespace testing;

class MockFlashMemoryDevice : public FlashMemoryDevice {
public:
    MOCK_METHOD(unsigned char, read,  (long address), (override));
    MOCK_METHOD(void,          write, (long address, unsigned char data), (override));
};

class DeviceDriverTest : public Test {
protected:
    MockFlashMemoryDevice mockHardware;
    DeviceDriver driver{ &mockHardware };
};

TEST_F(DeviceDriverTest, ReadReturnsSameValueWhenAllFiveReadsMatch) {
    EXPECT_CALL(mockHardware, read(0xFF))
        .Times(5)
        .WillRepeatedly(Return(0xAA));

    int result = driver.read(0xFF);
    EXPECT_EQ(0xAA, result);
}

TEST_F(DeviceDriverTest, ReadThrowsExceptionWhenValuesAreInconsistent) {
    EXPECT_CALL(mockHardware, read(0xFF))
        .WillOnce(Return(0xAA))
        .WillOnce(Return(0xAA))
        .WillOnce(Return(0xBB))
        .WillRepeatedly(Return(0xAA));

    EXPECT_THROW(driver.read(0xFF), ReadFailException);
}

int main() {
    ::testing::InitGoogleMock();
    return RUN_ALL_TESTS();
}
