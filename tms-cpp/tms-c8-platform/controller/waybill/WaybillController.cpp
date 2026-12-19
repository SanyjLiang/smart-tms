/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/27 22:30:00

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
#include "WaybillController.h"

#include "service/waybill/WaybillCostService.h"
#include "service/waybill/WaybillService.h"
#include "service/systemlog/SystemLogService.h"

#include <iostream>
#include <stdexcept>

WaybillPageJsonVO::Wrapper WaybillController::execQueryWaybills(
    const WaybillQuery::Wrapper& query, const PayloadDTO& payload)
{
    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    auto result = WaybillPageJsonVO::createShared();
    try
    {
        result->success(WaybillService().queryWaybills(query, enterpriseId));
    }
    catch (const std::invalid_argument& e)
    {
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, e.what());
    }
    catch (const std::exception& e)
    {
        std::cerr << "Waybill list query failed: " << e.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "waybill list query failed");
    }
    return result;
}

WaybillCostSummaryJsonVO::Wrapper WaybillController::execQueryWaybillCosts(
    const UInt64& waybillId, const PayloadDTO& payload)
{
    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");
    OATPP_ASSERT_HTTP(waybillId && waybillId.getValue(0) > 0, Status::CODE_400,
        "waybillId is required");

    auto result = WaybillCostSummaryJsonVO::createShared();
    try
    {
        result->success(WaybillCostService().queryCost(waybillId.getValue(0), enterpriseId));
    }
    catch (const std::invalid_argument& e)
    {
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, e.what());
    }
    catch (const std::exception& e)
    {
        std::cerr << "Waybill cost query failed: " << e.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "waybill cost query failed");
    }
    return result;
}

WaybillCostResultJsonVO::Wrapper WaybillController::execModifyWaybillCosts(
    const WaybillCostUpdateDTO::Wrapper& dto, const PayloadDTO& payload)
{
    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    auto result = WaybillCostResultJsonVO::createShared();
    std::string failReason;
    bool succeeded = false;
    try
    {
        result->success(WaybillCostService().modifyCosts(dto, enterpriseId));
        succeeded = true;
    }
    catch (const std::invalid_argument& e)
    {
        failReason = e.what();
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, e.what());
    }
    catch (const std::runtime_error& e)
    {
        failReason = e.what();
        std::cerr << "Waybill cost update failed: " << e.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "waybill cost update failed");
    }
    catch (const std::exception& e)
    {
        failReason = e.what();
        std::cerr << "Waybill cost update failed: " << e.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "waybill cost update failed");
    }
    // Report the operation to the system log service
    SystemLogService().addOperateLog(payload, u8"\u8FD0\u5355", u8"\u4FEE\u6539\u8FD0\u5355\u8D39\u7528",
        "/app/platform/waybill/modify-cost", "POST", std::string(), succeeded, failReason);
    if (succeeded)
    {
        SystemLogService().addDataTracerLog(payload, 6, dto->waybillId.getValue(0), 2, u8"\u4FEE\u6539\u8FD0\u5355\u8D39\u7528");
    }
    return result;
}
