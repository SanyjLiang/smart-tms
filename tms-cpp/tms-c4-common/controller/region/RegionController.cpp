/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18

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
#include "RegionController.h"
#include "service/region/RegionService.h"

RegionNameListJsonVO::Wrapper RegionController::execQueryChildRegionNames(
    const RegionQuery::Wrapper& query)
{
    auto result = RegionNameListJsonVO::createShared();

    if (!query)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }

    std::string errmsg = query->validate();
    if (!errmsg.empty())
    {
        result->init(nullptr, ResultStatus(errmsg, RS_PARAMS_INVALID.getCode()));
        return result;
    }

    // The child region names are provided by the service layer.
    try
    {
        result->success(RegionService().listChildRegionNames(query));
    }
    catch (const std::exception& error)
    {
        OATPP_LOGE("RegionController", "Name query failed: %s", error.what());
        result->fail(nullptr);
    }
    return result;
}
