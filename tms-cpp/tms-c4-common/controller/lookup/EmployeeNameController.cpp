/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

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
#include "EmployeeNameController.h"
#include "controller/QueryParameter.h"
#include "service/lookup/EmployeeNameService.h"
#include <charconv>

namespace {
std::string readQuery(const oatpp::web::protocol::http::QueryParams& params, const EmployeeNameQuery::Wrapper& query) {
    auto error = queryParameter::read(params, "actualName", query->actualName);
    if (!error.empty()) return error;
    oatpp::String raw;
    error = queryParameter::read(params, "departmentId", raw);
    if (!error.empty()) return error;
    if (raw) {
        v_uint64 id = 0;
        const auto end = raw->data() + raw->size();
        const auto parsed = std::from_chars(raw->data(), end, id);
        if (parsed.ec != std::errc{} || parsed.ptr != end) return ZH_WORDS_GETTER("employee.validation.departmentId");
        query->departmentId = id;
    }
    return query->validate();
}
}

std::shared_ptr<EmployeeNameController::OutgoingResponse> EmployeeNameController::execListNames(
    const QueryParams& params, const PayloadDTO& user) {
    const auto id = user.getId();
    std::int64_t employeeId = 0;
    const auto end = id.data() + id.size();
    const auto parsed = std::from_chars(id.data(), end, employeeId);
    OATPP_ASSERT_HTTP(parsed.ec == std::errc{} && parsed.ptr == end && employeeId > 0,
                      Status::CODE_403, "Employee identity required");
    auto query = EmployeeNameQuery::createShared();
    const auto error = readQuery(params, query);
    if (!error.empty()) return createDtoResponse(Status::CODE_400, queryParameter::invalidResult(error));
    auto result = EmployeeNameVO::createShared();
    result->success(EmployeeNameService().listNames(query, employeeId));
    return createDtoResponse(Status::CODE_200, result);
}
