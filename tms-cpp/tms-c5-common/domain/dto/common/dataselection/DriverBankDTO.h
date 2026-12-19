#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: serendipity
 @Date: 2026/11/20 22:20:00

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
#ifndef _DRIVER_BANK_DTO_
#define _DRIVER_BANK_DTO_
#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Columns follow t_driver_bank. bank_name and masked card numbers are not returned.
class DriverBankDTO : public oatpp::DTO
{
    DTO_INIT(DriverBankDTO, DTO);
    DTO_FIELD(Int64, bankId);
    DTO_FIELD_INFO(bankId) {
        info->description = ZH_WORDS_GETTER("driver_bank_select.field.bank_id");
        info->required = true;
    }
    DTO_FIELD(String, bankName);
    DTO_FIELD_INFO(bankName) {
        info->description = ZH_WORDS_GETTER("driver_bank_select.field.bank_id");
        info->required = false;
    }
    DTO_FIELD(String, accountName);
    DTO_FIELD_INFO(accountName) {
        info->description = ZH_WORDS_GETTER("driver_bank_select.field.account_name");
        info->required = true;
    }
    DTO_FIELD(String, bankAccount);
    DTO_FIELD_INFO(bankAccount) {
        info->description = ZH_WORDS_GETTER("driver_bank_select.field.bank_account");
        info->required = true;
    }
    DTO_FIELD(Int32, defaultFlag);
    DTO_FIELD_INFO(defaultFlag) {
        info->description = ZH_WORDS_GETTER("driver_bank_select.field.default_flag");
        info->required = true;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_DRIVER_BANK_DTO_
