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
#include "EmployeeNameService.h"
#include "dao/lookup/CommonLookupDAO.h"

oatpp::List<EmployeeNameDTO::Wrapper> EmployeeNameService::listNames(
    const EmployeeNameQuery::Wrapper& query, std::int64_t employeeId) {
    auto names = oatpp::List<EmployeeNameDTO::Wrapper>::createShared();
    for (const auto& employee : CommonLookupDAO().selectNames(query, employeeId)) {
        auto item = EmployeeNameDTO::createShared();
        item->employeeId = employee->getEmployeeId();
        ZO_STAR_DOMAIN_DO_TO_DTO(item, (*employee), actualName, ActualName);
        names->push_back(item);
    }
    return names;
}
