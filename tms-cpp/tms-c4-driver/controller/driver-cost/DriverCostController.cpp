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
#include "stdafx.h"
#include "DriverCostController.h"

#include <cctype>
#include <string>
#include <vector>

namespace
{
    // Build one record of the unified cost list.
    DriverCostDTO::Wrapper makeCost(
        int64_t costId,
        int32_t costType,
        const std::string& costTypeName,
        int32_t auditStatus,
        int64_t waybillId,
        const std::string& waybillNo,
        int64_t vehicleId,
        const std::string& plateNumber,
        double amount,
        const std::string& createTime)
    {
        auto one = DriverCostDTO::createShared();
        one->costId = costId;
        one->costType = costType;
        one->costTypeName = costTypeName;
        one->auditStatus = auditStatus;
        one->waybillId = waybillId;
        one->waybillNo = waybillNo;
        one->vehicleId = vehicleId;
        one->plateNumber = plateNumber;
        one->amount = amount;
        one->createTime = createTime;
        return one;
    }

    // Sample records of all supported cost types, matching the cost list prototype.
    std::vector<DriverCostDTO::Wrapper> buildSampleCosts()
    {
        return {
            makeCost(20005, 6, ZH_WORDS_GETTER("driver-cost.type.urea-pay"), 1,
                1, "TYD202610240011", 2, "GS1022", 200.00, "2026-10-24 09:30:00"),
            makeCost(20004, 2, ZH_WORDS_GETTER("driver-cost.type.oil-card-recharge"), 1,
                1, "TYD202610240011", 2, "GS1022", 500.00, "2026-10-23 16:20:00"),
            makeCost(20003, 5, ZH_WORDS_GETTER("driver-cost.type.etc-pay"), 1,
                3, "TYD202610170003", 2, "GS1022", 50.00, "2026-10-22 11:05:00"),
            makeCost(20002, 1, ZH_WORDS_GETTER("driver-cost.type.cash-apply"), 1,
                0, "", 2, "GS1021", 1212.00, "2026-10-21 08:40:00"),
            makeCost(20001, 3, ZH_WORDS_GETTER("driver-cost.type.cash-pay"), 2,
                3, "TYD202610170003", 2, "GS1022", 35.00, "2026-10-20 19:10:00"),
            makeCost(20000, 4, ZH_WORDS_GETTER("driver-cost.type.oil-pay"), 3,
                1, "TYD202610240011", 2, "GS1022", 300.00, "2026-10-19 14:35:00")
        };
    }

    // Build the full detail of one cost record.
    DriverCostDetailDTO::Wrapper makeDetail(const DriverCostDTO::Wrapper& one)
    {
        auto detail = DriverCostDetailDTO::createShared();
        detail->costId = one->costId;
        detail->costType = one->costType;
        detail->costTypeName = one->costTypeName;
        detail->auditStatus = one->auditStatus;
        detail->waybillId = one->waybillId;
        detail->waybillNo = one->waybillNo;
        detail->vehicleId = one->vehicleId;
        detail->plateNumber = one->plateNumber;
        detail->amount = one->amount;
        detail->createTime = one->createTime;

        detail->vouchers = oatpp::List<oatpp::String>::createShared();
        detail->vouchers->push_back("pr/car-cost/cost_1.png");
        detail->vouchers->push_back("pr/car-cost/cost_2.png");
        detail->remark = "Cost record reported on the way";
        detail->auditRemark = "";
        detail->customerShortName = "Customer A";
        detail->orderNo = "DD202610240011";
        detail->businessTime = "2026-10-24 08:30:00";
        detail->route = "Luoyang - Zhengzhou";
        detail->loadTime = "2026-10-24 07:00:00";
        detail->unloadTime = "2026-10-24 18:00:00";
        return detail;
    }

    // Check whether the cost id only contains digits.
    bool isNumber(const std::string& value)
    {
        if (value.empty()) return false;
        for (char ch : value)
        {
            if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
        }
        return true;
    }

    // Read the first ten characters of a datetime string as its date part.
    std::string datePart(const std::string& dateTime)
    {
        return dateTime.size() >= 10 ? dateTime.substr(0, 10) : dateTime;
    }
}

DriverCostPageJsonVO::Wrapper DriverCostController::execQueryDriverCostPage(const DriverCostQuery::Wrapper& query)
{
    auto jvo = DriverCostPageJsonVO::createShared();
    if (!query)
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    // Validate the query conditions before doing any business work.
    std::string errmsg = query->validate();
    if (errmsg != "")
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    const int32_t costType = query->costType ? query->costType.getValue(0) : 0;
    const int32_t auditStatus = query->auditStatus ? query->auditStatus.getValue(0) : 0;
    const std::string keyword = query->keyword ? query->keyword.getValue("") : "";
    const std::string startDate = query->startDate ? query->startDate.getValue("") : "";
    const std::string endDate = query->endDate ? query->endDate.getValue("") : "";

    std::vector<DriverCostDTO::Wrapper> matched;
    for (auto& one : buildSampleCosts())
    {
        if (costType > 0 && one->costType.getValue(0) != costType) continue;
        if (auditStatus > 0 && one->auditStatus.getValue(0) != auditStatus) continue;
        if (startDate != "" && datePart(one->createTime.getValue("")) < startDate) continue;
        if (endDate != "" && datePart(one->createTime.getValue("")) > endDate) continue;
        if (keyword != "")
        {
            const std::string waybillNo = one->waybillNo.getValue("");
            const std::string plateNumber = one->plateNumber.getValue("");
            if (waybillNo.find(keyword) == std::string::npos && plateNumber.find(keyword) == std::string::npos)
            {
                continue;
            }
        }
        matched.push_back(one);
    }

    uint64_t pageIndex = query->pageIndex ? query->pageIndex.getValue(1) : 1;
    uint64_t pageSize = query->pageSize ? query->pageSize.getValue(10) : 10;
    if (pageIndex == 0) pageIndex = 1;
    if (pageSize == 0) pageSize = 10;

    auto pages = DriverCostPageDTO::createShared();
    pages->pageIndex = pageIndex;
    pages->pageSize = pageSize;
    pages->total = static_cast<int64_t>(matched.size());
    pages->calcPages();

    const uint64_t begin = (pageIndex - 1) * pageSize;
    for (uint64_t i = begin; i < matched.size() && i < begin + pageSize; ++i)
    {
        pages->addData(matched[i]);
    }

    jvo->success(pages);
    return jvo;
}

DriverCostJsonVO::Wrapper DriverCostController::execQueryDriverCostDetail(const String& costId)
{
    auto jvo = DriverCostJsonVO::createShared();
    if (!costId || costId->empty())
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    const std::string id = costId.getValue("");
    if (!isNumber(id))
    {
        jvo->init(nullptr, RS_PARAMS_INVALID);
        return jvo;
    }

    for (auto& one : buildSampleCosts())
    {
        if (std::to_string(one->costId.getValue(0)) == id)
        {
            jvo->success(makeDetail(one));
            return jvo;
        }
    }

    jvo->fail(nullptr);
    return jvo;
}

DriverCostPageJsonVO::Wrapper DriverCostController::examplePage()
{
    auto pages = DriverCostPageDTO::createShared();
    pages->pageIndex = 1;
    pages->pageSize = 10;
    pages->total = 1;
    pages->calcPages();
    pages->addData(buildSampleCosts().front());

    auto jvo = DriverCostPageJsonVO::createShared();
    jvo->success(pages);
    return jvo;
}

DriverCostJsonVO::Wrapper DriverCostController::exampleDetail()
{
    auto jvo = DriverCostJsonVO::createShared();
    jvo->success(makeDetail(buildSampleCosts().front()));
    return jvo;
}
