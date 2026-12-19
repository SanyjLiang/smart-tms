#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef WAYBILL_SUMMARY_DTO_H
#define WAYBILL_SUMMARY_DTO_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class WaybillSummaryDTO : public oatpp::DTO
{
    DTO_INIT(WaybillSummaryDTO, DTO);

    DTO_FIELD(UInt64, waybillId);
    DTO_FIELD_INFO(waybillId) { info->description = ZH_WORDS_GETTER("waybill.field.waybillId"); }
    DTO_FIELD(String, waybillNumber);
    DTO_FIELD_INFO(waybillNumber) { info->description = ZH_WORDS_GETTER("waybill.field.waybillNumber"); }
    DTO_FIELD(Int32, waybillStatus);
    DTO_FIELD_INFO(waybillStatus) { info->description = ZH_WORDS_GETTER("waybill.field.waybillStatus"); }
    DTO_FIELD(String, routeName);
    DTO_FIELD_INFO(routeName) { info->description = ZH_WORDS_GETTER("waybill.field.routeName"); }
    DTO_FIELD(String, leadSealNumber);
    DTO_FIELD_INFO(leadSealNumber) { info->description = ZH_WORDS_GETTER("waybill.field.leadSealNumber"); }
    DTO_FIELD(String, driverName);
    DTO_FIELD_INFO(driverName) { info->description = ZH_WORDS_GETTER("waybill.field.driverName"); }
    DTO_FIELD(String, vehicleNumber);
    DTO_FIELD_INFO(vehicleNumber) { info->description = ZH_WORDS_GETTER("waybill.field.vehicleNumber"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif // WAYBILL_SUMMARY_DTO_H
