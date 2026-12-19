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
#include "PicController.h"
#include "service/common/home/PicService.h"

PicListJsonVO::Wrapper PicController::execQueryPicList(const String& value, const PayloadDTO& payload)
{
    auto result = PicListJsonVO::createShared();
    auto query = PicQuery::createShared();
    // Reject signs and trailing characters before numeric conversion.
    if (value)
    {
        query->type = nullptr;
        if (!value->empty() && value->find_first_not_of("0123456789") == std::string::npos)
        {
            try
            {
                query->type = std::stoi(*value);
            }
            catch (const std::out_of_range&)
            {
                query->type = nullptr;
            }
        }
    }
    const std::string error = query->validate();
    if (!error.empty())
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    try
    {
        result->success(PicService().queryPicList(query, payload));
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
