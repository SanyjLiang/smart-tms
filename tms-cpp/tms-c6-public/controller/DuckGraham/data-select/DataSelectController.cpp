/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/21 13:30:00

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
#include "DataSelectController.h"
#include "../../../service/DuckGraham/data-select/DataSelectService.h"


// DataSelectController.cpp
InTransitCostItemListVO::Wrapper DataSelectController::execQueryInTransitCostItemList(const DataSelectQuery::Wrapper& query)
{
    auto result = InTransitCostItemListVO::createShared();
    try
    {
        // All filters are optional, validation is done in the service layer
        return DataSelectService().getInTransitCostItemList(query);
    }
    catch (const std::invalid_argument& error)
    {
        // Validation and business rule errors keep their reason in the message
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error.what();
        return result;
    }
    catch (const std::exception& error)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = error.what();
        return result;
    }
}