#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zone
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
#ifndef _DATA_SELECTION_CONTROLLER_ZONE_H_
#define _DATA_SELECTION_CONTROLLER_ZONE_H_
#include "domain/query/dataSelection/DictionaryValueQuery.h"
#include "domain/query/dataSelection/AreaChildrenQuery.h"
#include "domain/query/dataSelection/ShipperNameQuery.h"
#include "domain/vo/dataSelection/DataSelectionVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

class DataSelectionController_Zone : public oatpp::web::server::api::ApiController {
    API_ACCESS_DECLARE(DataSelectionController_Zone);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.dictionary.summary"),
        queryDictionaryNames, DictionaryValueJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(DictionaryValueQuery);
        info->description = ZH_WORDS_GETTER("data-selection.dictionary.description");
        auto example = DictionaryValueJsonVO::createShared();
        auto values = oatpp::List<DictionaryValueDTO::Wrapper>::createShared();
        auto row = DictionaryValueDTO::createShared();
        row->dictValueId = 101; row->valueCode = "truck"; row->valueName = "Truck"; row->sort = 0;
        values->push_back(row);
        example->success(values);
        info->addResponse<DictionaryValueJsonVO::Wrapper>(Status::CODE_200, "application/json")
            .addExample("success", example);
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/data-selection/query-dict-name",
        queryDictionaryNames, REQUEST(std::shared_ptr<IncomingRequest>, request),
        auto result = execQueryDictionaryNames(request->getQueryParameters());
        recordOperation(request, authObject->getPayload(), "query-dict-name", result->code.getValue(9994));
        return createDtoResponse(Status::CODE_200, result);
    );

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.area.summary"),
        queryAreaChildren, AreaNameJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(AreaChildrenQuery);
        info->description = ZH_WORDS_GETTER("data-selection.area.description");
        auto example = AreaNameJsonVO::createShared();
        auto values = oatpp::List<AreaNameDTO::Wrapper>::createShared();
        auto row = AreaNameDTO::createShared();
        row->areaCode = "110000"; row->areaName = "Beijing"; row->subCount = 16;
        values->push_back(row);
        example->success(values);
        info->addResponse<AreaNameJsonVO::Wrapper>(Status::CODE_200, "application/json")
            .addExample("success", example);
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/data-selection/query-area",
        queryAreaChildren, REQUEST(std::shared_ptr<IncomingRequest>, request),
        auto result = execQueryAreaChildren(request->getQueryParameters());
        recordOperation(request, authObject->getPayload(), "query-area", result->code.getValue(9994));
        return createDtoResponse(Status::CODE_200, result);
    );

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.shipper.summary"),
        queryShipperNames, ShipperNamePageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(ShipperNameQuery);
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        info->description = ZH_WORDS_GETTER("data-selection.shipper.description");
        auto example = ShipperNamePageJsonVO::createShared();
        auto page = ShipperNamePageDTO::createShared();
        auto row = ShipperNameDTO::createShared();
        row->shipperId = 1001; row->consignor = "Sample Logistics";
        page->total = v_int64(1); page->calcPages(); page->addData(row);
        example->success(page);
        info->addResponse<ShipperNamePageJsonVO::Wrapper>(Status::CODE_200, "application/json")
            .addExample("success", example);
    );
    API_HANDLER_ENDPOINT_OPTION_AUTH(API_M_GET, "/app/common/data-selection/query-shipper",
        queryShipperNames, REQUEST(std::shared_ptr<IncomingRequest>, request),
        auto result = execQueryShipperNames(request->getQueryParameters(), authObject->getPayload());
        recordOperation(request, authObject->getPayload(), "query-shipper", result->code.getValue(9994));
        return createDtoResponse(Status::CODE_200, result);
    );
private:
    void recordOperation(const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& payload,
        const char* method, int32_t resultCode);
    DictionaryValueJsonVO::Wrapper execQueryDictionaryNames(const QueryParams& queryParams);
    AreaNameJsonVO::Wrapper execQueryAreaChildren(const QueryParams& queryParams);
    ShipperNamePageJsonVO::Wrapper execQueryShipperNames(const QueryParams& queryParams, const PayloadDTO& payload);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // _DATA_SELECTION_CONTROLLER_ZONE_H_
