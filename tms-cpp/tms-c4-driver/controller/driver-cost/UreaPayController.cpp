/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/19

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
#include "UreaPayController.h"
#include "dao/driver-cost/UreaPayDAO.h"
#include "service/driver-cost/UreaPayService.h"

namespace
{
    template<typename DTO, typename Execute>
    UreaPayJsonVO::Wrapper executeRequest(const DTO& dto, const std::string& driverId, Execute execute)
    {
        auto result = UreaPayJsonVO::createShared();
        const std::string error = dto ? dto->validate() : u8"请求体不能为空";
        if (!error.empty())
        {
            result->init(nullptr, ResultStatus(error, RS_PARAMS_INVALID.getCode()));
            return result;
        }
        // 司机编号只能取自认证后的 token，不能使用请求体中的身份信息。
        if (!DriverCostValidation::validateId(oatpp::String(driverId), "driverId").empty())
        {
            result->init(nullptr, ResultStatus(u8"登录身份无效，请重新登录", 401));
            return result;
        }
        try
        {
            if (!DbInit::getConnPool()) throw std::runtime_error("尿素 database pool is not initialized");
            UreaPayDAO dao;
            UreaPayService service(dao);
            auto data = execute(service, std::stoll(driverId));
            result->success(data);
        }
        catch (const UreaPayBusinessError& error)
        {
            result->init(nullptr, ResultStatus(error.what(), RS_FAIL.getCode()));
        }
        catch (const sql::SQLException& error)
        {
            // 不把 SQL、数据库地址或内部异常内容返回给客户端。
            OATPP_LOGE("UreaPayController", "Database error code: %d", error.getErrorCode());
            result->init(nullptr, ResultStatus(u8"尿素费用保存失败，请稍后重试；重试前请先确认是否已保存", RS_SERVER_ERROR.getCode()));
        }
        catch (const std::exception&)
        {
            OATPP_LOGE("UreaPayController", "尿素 request failed");
            result->init(nullptr, ResultStatus(u8"尿素费用处理失败，请稍后重试", RS_SERVER_ERROR.getCode()));
        }
        return result;
    }
}

UreaPayJsonVO::Wrapper UreaPayController::executeAddUreaPay(const UreaPayAddDTO::Wrapper& dto, const std::string& driverId)
{
    return executeRequest(dto, driverId, [&](UreaPayService& service, int64_t id) { return service.addUreaPay(dto, id); });
}

