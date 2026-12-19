/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yiqi
 @Date: 2026/11/28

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
#include "DriverController.h"
#include "service/driver/profile/DriverProfileService.h"
#include "service/systemlog/SystemLogService.h"
#include"../../../controller/ApiDeclarativeServicesHelper.h"

DriverJsonVO::Wrapper DriverController::executeQueryDriver(const PayloadDTO& authPayload)
{
    auto response = DriverJsonVO::createShared();
    const auto data = DriverProfileService().queryProfile(authPayload);
    if (!data) { response->fail(nullptr); return response; }
    response->success(data);
    return response;
}

DriverJsonVO::Wrapper DriverController::executeUpdateDriver(const DriverUpdateDTO::Wrapper& dto, const PayloadDTO& authPayload)
{
    auto response = DriverJsonVO::createShared();
    if (!dto) { response->init(nullptr, RS_PARAMS_INVALID); return response; }
    const auto error = dto->validate();
    if (!error.empty()) { response->init(nullptr, RS_PARAMS_INVALID); response->message = error; return response; }
    if (!DriverProfileService().updateProfile(dto, authPayload))
    {
        SystemLogService().addOperateLog(authPayload, u8"\u53F8\u673A", u8"\u4FEE\u6539\u53F8\u673A\u8D44\u6599",
            "/app/platform/driver/modify-driver", "POST", std::string(), false, "update driver profile failed");
        response->fail(nullptr);
        return response;
    }
    // Report the operation to the system log service
    SystemLogService().addOperateLog(authPayload, u8"\u53F8\u673A", u8"\u4FEE\u6539\u53F8\u673A\u8D44\u6599",
        "/app/platform/driver/modify-driver", "POST", std::string(), true, std::string());
    uint64_t driverId = 0;
    try { driverId = std::stoull(dto->driver_id.getValue("")); } catch (...) {}
    if (driverId > 0)
    {
        SystemLogService().addDataTracerLog(authPayload, 3, driverId, 2, u8"\u4FEE\u6539\u53F8\u673A\u8D44\u6599");
    }
    
    response->success(dto);
    return response;
}
