#include <gmock/gmock.h>

#include "port_io.h"

namespace bsdsensors {

class MockPortIO : public PortIO {
    public:
        MOCK_METHOD(Status, Init, (), (override));
        MOCK_METHOD(Status, ReadByte, (const AddressType&, uint8_t*), (override));
        MOCK_METHOD(Status, WriteByte, (const AddressType&, const uint8_t), (override));
};

}
