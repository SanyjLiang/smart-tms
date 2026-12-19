/*
 Copyright Zero One Star. All rights reserved.

 @Author: Serendipity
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
#include "OilCardController.h"
#include "service/common/dataselection/OilCardService.h"

OilCardJsonVO::Wrapper createOilCardTestData()
{
    auto response = OilCardJsonVO::createShared();
    auto row = OilCardDTO::createShared();
    row->oilCardId = 1;
    row->oilCardNo = "27831928293101";
    row->type = 1;
    response->data->push_back(row);
    response->success(response->data);
    return response;
}

OilCardJsonVO::Wrapper OilCardController::execQueryOilCard(const OilCardQuery::Wrapper& query, const PayloadDTO& payload)
{
    auto vo = OilCardJsonVO::createShared();
    if (!query) { vo->init(nullptr, RS_PARAMS_INVALID); return vo; }
    const auto error = query->validate();
    if (!error.empty()) { vo->init(nullptr, RS_PARAMS_INVALID); vo->message = error; return vo; }
    vo->success(OilCardService().queryByDriver(query, payload));
    return vo;
}
