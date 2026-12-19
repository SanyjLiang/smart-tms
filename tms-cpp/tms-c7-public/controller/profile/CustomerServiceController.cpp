/*
 Copyright Zero One Star. All rights reserved.

 @Author: kk
 @Date: 2026/11/20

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
#include "CustomerServiceController.h"
#include "service/profile/ProfileService.h"
#include "service/systemlog/SystemLogService.h"

#include <stdexcept>

StringJsonVO::Wrapper CustomerServiceController::execAddCustomerService(
    const CustomerServiceDTO::Wrapper& dto, const PayloadDTO& creator)
{
    auto response = StringJsonVO::createShared();
    if (!dto)
    {
        response->init(nullptr, RS_PARAMS_INVALID);
        response->message = "request body is required";
        return response;
    }
    const std::string error = dto->validate();
    if (!error.empty())
    {
        response->init(nullptr, RS_PARAMS_INVALID);
        response->message = error;
        return response;
    }

    const auto serialized = getDefaultObjectMapper()->writeToString(dto);
    const std::string param = serialized ? *serialized : std::string();
    bool succeeded = false;
    std::string failReason;
    try
    {
        response->success(ProfileService().addCustomerService(dto, creator));
        succeeded = true;
    }
    catch (const std::invalid_argument& e)
    {
        failReason = e.what();
        response->init(nullptr, RS_PARAMS_INVALID);
        response->message = failReason;
    }
    catch (const std::runtime_error& e)
    {
        failReason = e.what();
        response->init(nullptr, RS_FAIL);
        response->message = failReason;
    }
    catch (const std::exception& e)
    {
        failReason = e.what();
        response->init(nullptr, RS_SERVER_ERROR);
        response->message = failReason;
    }
    // 向系统日志服务上报操作日志
    SystemLogService().addOperateLog(creator, u8"联系客服", u8"提交联系客服留言",
        "/app/common/mine/add-customer-service", "POST", param, succeeded, failReason);
    return response;
}
