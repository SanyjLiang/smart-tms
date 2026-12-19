/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#include "CustomerServiceController.h"
#include "service/common/mine/CustomerServiceService.h"


StringJsonVO::Wrapper CustomerServiceController::execSubmitContactCustomer(
    const CustomerServiceQuestionDTO::Wrapper& dto, const PayloadDTO& payload)
{
    auto result = StringJsonVO::createShared();
    const std::string error = dto ? dto->validate() : "request body is required";
    if (!error.empty())
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    try
    {
        result->success(CustomerServiceService().submit(dto, payload));
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}
