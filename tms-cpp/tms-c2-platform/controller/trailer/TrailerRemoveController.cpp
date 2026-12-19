/*
 Copyright Zero One Star. All rights reserved.

 @Author: xiaolu
 @Date: 2026/11/22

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
#include "TrailerRemoveController.h"
#include "StrictJsonRequest.h"
#include <unordered_set>

namespace {
NoDataJsonVO::Wrapper trailerResponse(ResultStatus status)
{
    auto result = NoDataJsonVO::createShared();
    result->init(status);
    return result;
}
}

void TrailerRemoveController::addExamples(const std::shared_ptr<oatpp::web::server::api::Endpoint::Info>& info)
{
    auto& response = info->responses.at(Status::CODE_200);
    response.addExample("success", trailerResponse(RS_SUCCESS));
    response.addExample("invalidParameters", trailerResponse(RS_PARAMS_INVALID));
    response.addExample("serverError", trailerResponse(RS_SERVER_ERROR));
    response.addExample("serviceUnavailable", trailerResponse(RS_SERVER_BUSY));
}

NoDataJsonVO::Wrapper TrailerRemoveController::execRemoveTrailer(
    const std::shared_ptr<IncomingRequest>& request, const PayloadDTO& actor)
{
    const auto dto = StrictJsonRequest::read<TrailerRemoveDTO::Wrapper>(*request);
    if (!dto || !dto->bracketIdList || dto->bracketIdList->empty()) {
        return trailerResponse(RS_PARAMS_INVALID);
    }

    std::vector<std::int64_t> ids;
    std::unordered_set<std::int64_t> seen;
    ids.reserve(dto->bracketIdList->size());
    for (const auto& id : *dto->bracketIdList) {
        if (!id || id <= 0) {
            return trailerResponse(RS_PARAMS_INVALID);
        }
        if (seen.insert(*id).second) {
            ids.push_back(*id);
        }
    }

    if (!service) {
        return trailerResponse(RS_SERVER_BUSY);
    }
    try {
        return trailerResponse(service->removeTrailers(ids, actor));
    } catch (const std::exception&) {
        OATPP_LOGE("TrailerRemoveController", "Trailer removal failed");
        return trailerResponse(RS_SERVER_ERROR);
    }
}
