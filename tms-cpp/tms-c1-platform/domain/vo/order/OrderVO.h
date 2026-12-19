#pragma once
#ifndef _ORDER_VO_
#define _ORDER_VO_
#include "../../GlobalInclude.h"
#include "../../dto/order/OrderDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Json VO of the order detail
class OrderJsonVO : public JsonVO<OrderDetailDTO::Wrapper> {
    DTO_INIT(OrderJsonVO, JsonVO<OrderDetailDTO::Wrapper>);
};

// Json VO of the order identity, returned by the add order endpoint
class OrderIdentityJsonVO : public JsonVO<OrderIdentityDTO::Wrapper> {
	DTO_INIT(OrderIdentityJsonVO, JsonVO<OrderIdentityDTO::Wrapper>);
};

// Json VO of the order page
class OrderPageJsonVO : public JsonVO<OrderPageDTO::Wrapper> {
    DTO_INIT(OrderPageJsonVO, JsonVO<OrderPageDTO::Wrapper>);
};

// Assignment of a driver and a vehicle to an order
class OrderAssignmentVO : public oatpp::DTO {
    DTO_INIT(OrderAssignmentVO, DTO);

    // Waybill id
    API_DTO_FIELD_DEFAULT(Int64, waybillId, ZH_WORDS_GETTER("waybill.field.waybillId"));
    // Waybill number
    API_DTO_FIELD_DEFAULT(String, waybillNumber, ZH_WORDS_GETTER("waybill.field.waybillNumber"));
    // Driver id
    API_DTO_FIELD_DEFAULT(Int64, driverId, ZH_WORDS_GETTER("order.field.driverId"));
    // Driver name
    API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("order.field.driverName"));
    // Vehicle id
    API_DTO_FIELD_DEFAULT(Int64, vehicleId, ZH_WORDS_GETTER("order.field.vehicleId"));
    // Vehicle number
    API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("order.field.vehicleNumber"));
};

// Result of the assign driver endpoint
class OrderAssignDriverVO : public OrderAssignmentVO {
    DTO_INIT(OrderAssignDriverVO, OrderAssignmentVO);

    // Order id
    API_DTO_FIELD_DEFAULT(Int64, orderId, ZH_WORDS_GETTER("order.field.orderId"));
    // Schedule flag, 0 not assigned, 1 assigned
    API_DTO_FIELD_DEFAULT(Int32, scheduleFlag, ZH_WORDS_GETTER("order.field.scheduleFlag"));
};

// Json VO of the assign driver result
class OrderAssignDriverJsonVO : public JsonVO<OrderAssignDriverVO::Wrapper> {
    DTO_INIT(OrderAssignDriverJsonVO, JsonVO<OrderAssignDriverVO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
#endif // !_ORDER_VO_
