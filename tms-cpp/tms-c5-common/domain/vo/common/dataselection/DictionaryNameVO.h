/*
 Copyright Zero One Star. All rights reserved.

 @Author: Yi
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
*/#ifndef _DICTIONARY_NAME_VO_
#define _DICTIONARY_NAME_VO_

#include "domain/GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * One dictionary value of the dictionary name list.
 * The fields follow the c8 contract: dictValueId, valueCode, valueName, sort.
 */
class DictionaryNameVO : public oatpp::DTO
{
	DTO_INIT(DictionaryNameVO, DTO);
	// Dictionary value ID, mapped from t_dict_value.dict_value_id by the dao layer
	DTO_FIELD(Int64, dictValueId);
	DTO_FIELD_INFO(dictValueId) {
		info->description = ZH_WORDS_GETTER("dictionary-name.field.dictValueId");
		info->required = true;
	}
	// Dictionary value code, mapped from t_dict_value.value_code by the dao layer
	DTO_FIELD(String, valueCode);
	DTO_FIELD_INFO(valueCode) {
		info->description = ZH_WORDS_GETTER("dictionary-name.field.valueCode");
		info->required = true;
	}
	// Dictionary value name, mapped from t_dict_value.value_name by the dao layer
	DTO_FIELD(String, valueName);
	DTO_FIELD_INFO(valueName) {
		info->description = ZH_WORDS_GETTER("dictionary-name.field.valueName");
		info->required = true;
	}
	// Sort number, mapped from t_dict_value.sort by the dao layer
	DTO_FIELD(Int32, sort);
	DTO_FIELD_INFO(sort) {
		info->description = ZH_WORDS_GETTER("dictionary-name.field.sort");
		info->required = false;
	}
};

using DictionaryNameListJsonVO = ListJsonVO<DictionaryNameVO::Wrapper>;

#include OATPP_CODEGEN_END(DTO)

#endif // !_DICTIONARY_NAME_VO_