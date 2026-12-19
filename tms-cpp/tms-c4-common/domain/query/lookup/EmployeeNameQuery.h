#pragma once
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
#ifndef C4_COMMON_EMPLOYEE_NAME_QUERY_H
#define C4_COMMON_EMPLOYEE_NAME_QUERY_H

#include "domain/GlobalInclude.h"
#include <openssl/asn1.h>

#include OATPP_CODEGEN_BEGIN(DTO)

class EmployeeNameQuery : public oatpp::DTO {
    DTO_INIT(EmployeeNameQuery, DTO);
    API_DTO_FIELD_REQUIRE(oatpp::String, actualName, ZH_WORDS_GETTER("employee.field.actualName"), false);
    API_DTO_FIELD_REQUIRE(oatpp::UInt64, departmentId, ZH_WORDS_GETTER("employee.field.departmentId"), false);

    std::string validate() const {
        if (departmentId && *departmentId <= 0) return ZH_WORDS_GETTER("employee.validation.departmentId");
        if (!actualName || actualName->empty()) return {};

        constexpr size_t MAX_NAME_LENGTH = 30;
        const auto* bytes = reinterpret_cast<const unsigned char*>(actualName->data());
        size_t count = 0;
        bool hasText = false;
        for (size_t pos = 0; pos < actualName->size();) {
            unsigned long codePoint = 0;
            const auto remaining = actualName->size() - pos;
            const auto size = UTF8_getc(bytes + pos, static_cast<int>(remaining < 4 ? remaining : 4), &codePoint);
            ++count;
            if (size <= 0 || codePoint < 0x20 || codePoint == 0x7f || count > MAX_NAME_LENGTH) {
                return ZH_WORDS_GETTER("employee.validation.actualName");
            }
            if (codePoint != ' ' && codePoint != 0x3000) hasText = true;
            pos += size;
        }
        return hasText ? std::string{} : ZH_WORDS_GETTER("employee.validation.actualName");
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // C4_COMMON_EMPLOYEE_NAME_QUERY_H
