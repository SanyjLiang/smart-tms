#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: H-DEAL
 @Date: 2026/11/26 10:00:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _DRIVERCOST_DTO_
#define _DRIVERCOST_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// One record of the unified driver cost list.
class DriverCostDTO : public oatpp::DTO
{
    DTO_INIT(DriverCostDTO, DTO);

    // Cost ledger id
    API_DTO_FIELD(Int64, costId, ZH_WORDS_GETTER("driver-cost.field.costId"), false, 20005);

    // Cost type: 1 cash apply, 2 oil card recharge, 3 cash pay, 4 oil pay, 5 ETC pay, 6 urea pay
    API_DTO_FIELD(Int32, costType, ZH_WORDS_GETTER("driver-cost.field.costType"), false, 6);

    // Cost type name
    API_DTO_FIELD(String, costTypeName, ZH_WORDS_GETTER("driver-cost.field.costTypeName"), false, "Urea pay");

    // Audit status: 1 pending, 2 approved, 3 rejected
    API_DTO_FIELD(Int32, auditStatus, ZH_WORDS_GETTER("driver-cost.field.auditStatus"), false, 1);

    // Waybill id
    API_DTO_FIELD(Int64, waybillId, ZH_WORDS_GETTER("driver-cost.field.waybillId"), false, 1);

    // Waybill number
    API_DTO_FIELD(String, waybillNo, ZH_WORDS_GETTER("driver-cost.field.waybillNo"), false, "TYD202610240011");

    // Vehicle id
    API_DTO_FIELD(Int64, vehicleId, ZH_WORDS_GETTER("driver-cost.field.vehicleId"), false, 2);

    // Plate number
    API_DTO_FIELD(String, plateNumber, ZH_WORDS_GETTER("driver-cost.field.plateNumber"), false, "GS1022");

    // Cost amount
    API_DTO_FIELD(Float64, amount, ZH_WORDS_GETTER("driver-cost.field.amount"), false, 200.00);

    // Create time
    API_DTO_FIELD(String, createTime, ZH_WORDS_GETTER("driver-cost.field.createTime"), false, "2026-10-24 09:30:00");
};

// Full detail of one unified driver cost record.
class DriverCostDetailDTO : public DriverCostDTO
{
    DTO_INIT(DriverCostDetailDTO, DriverCostDTO);

    // Voucher attachments
    DTO_FIELD(List<String>, vouchers) = {};
    DTO_FIELD_INFO(vouchers) {
        info->description = ZH_WORDS_GETTER("driver-cost.field.vouchers");
    }

    // Remark
    API_DTO_FIELD(String, remark, ZH_WORDS_GETTER("driver-cost.field.remark"), false, "Urea refill on the way");

    // Audit remark
    API_DTO_FIELD(String, auditRemark, ZH_WORDS_GETTER("driver-cost.field.auditRemark"), false, "");

    // Customer short name of the waybill
    API_DTO_FIELD(String, customerShortName, ZH_WORDS_GETTER("driver-cost.field.customerShortName"), false, "Customer A");

    // Order number of the waybill
    API_DTO_FIELD(String, orderNo, ZH_WORDS_GETTER("driver-cost.field.orderNo"), false, "DD202610240011");

    // Business time of the waybill
    API_DTO_FIELD(String, businessTime, ZH_WORDS_GETTER("driver-cost.field.businessTime"), false, "2026-10-24 08:30:00");

    // Route of the waybill
    API_DTO_FIELD(String, route, ZH_WORDS_GETTER("driver-cost.field.route"), false, "Luoyang - Zhengzhou");

    // Load time of the waybill
    API_DTO_FIELD(String, loadTime, ZH_WORDS_GETTER("driver-cost.field.loadTime"), false, "2026-10-24 07:00:00");

    // Unload time of the waybill
    API_DTO_FIELD(String, unloadTime, ZH_WORDS_GETTER("driver-cost.field.unloadTime"), false, "2026-10-24 18:00:00");
};

// One page of unified driver cost records.
class DriverCostPageDTO : public PageDTO<DriverCostDTO::Wrapper>
{
    DTO_INIT(DriverCostPageDTO, PageDTO<DriverCostDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVERCOST_DTO_
