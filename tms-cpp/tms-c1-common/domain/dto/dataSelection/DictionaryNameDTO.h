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
#ifndef _DICTIONARYNAMEDTO_H_
#define _DICTIONARYNAMEDTO_H_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
class DictionaryNameDTO : public oatpp::DTO {
    DTO_INIT(DictionaryNameDTO, DTO);
    DTO_FIELD(String, dictKeyId) = "1";
    DTO_FIELD_INFO(dictKeyId) {
        info->description = ZH_WORDS_GETTER("data-selection.field.dict-key-id");
        info->required = true;
    }
    DTO_FIELD(String, keyCode) = "waybill_status";
    DTO_FIELD_INFO(keyCode) {
        info->description = ZH_WORDS_GETTER("data-selection.field.key-code");
        info->required = true;
    }
    DTO_FIELD(String, keyName) = ZH_WORDS_GETTER("data-selection.example.dictionary");
    DTO_FIELD_INFO(keyName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.key-name");
        info->required = true;
    }
};
#include OATPP_CODEGEN_END(DTO)
#endif
