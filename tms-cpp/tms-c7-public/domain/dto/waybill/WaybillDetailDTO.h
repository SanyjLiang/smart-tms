#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: yeyushengfan
 @Date: 2026/11/20

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_DETAIL_DTO_H
#define WAYBILL_DETAIL_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillDetailDTO : public oatpp::DTO
{
    DTO_INIT(WaybillDetailDTO, DTO);

    DTO_FIELD(Int64, waybillId);
    DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybill-id"); }
    DTO_FIELD(String, waybillNumber);
    DTO_FIELD_INFO(waybillNumber) { info->description = ZH_WORDS_GETTER("waybill.field.waybill-number"); }
    DTO_FIELD(Int32, waybillStatus);
    DTO_FIELD_INFO(waybillStatus) { info->description = ZH_WORDS_GETTER("waybill.field.waybill-status"); }
    DTO_FIELD(String, routeName);
    DTO_FIELD_INFO(routeName) { info->description = ZH_WORDS_GETTER("waybill.field.route-name"); }
    DTO_FIELD(String, leadSealNumber);
    DTO_FIELD_INFO(leadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.lead-seal-number"); }
    DTO_FIELD(String, driverName);
    DTO_FIELD_INFO(driverName) { info->description = ZH_WORDS_GETTER("waybill.field.driver-name"); }
    DTO_FIELD(String, vehicleNumber);
    DTO_FIELD_INFO(vehicleNumber) { info->description = ZH_WORDS_GETTER("waybill.field.vehicle-number"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_DETAIL_DTO_H
