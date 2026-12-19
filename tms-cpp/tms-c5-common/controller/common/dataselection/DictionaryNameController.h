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
*/#pragma once
#ifndef _DICTIONARY_NAME_CONTROLLER_
#define _DICTIONARY_NAME_CONTROLLER_

#include "domain/vo/BaseJsonVO.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/query/common/dataselection/DictNameQuery.h"
#include "domain/vo/common/dataselection/DictionaryNameVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("dictionary-name.tag")

/**
 * Controller of the dictionary value name list interface.
 * dictKeyCode selects the dictionary and keyword filters the value name.
 */
class DictionaryNameController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DictionaryNameController);
public:
	// Get the dictionary value name list
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("dictionary-name.summary"), queryDictionaryNames,
		DictionaryNameListJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(DictNameQuery);
		info->description = ZH_WORDS_GETTER("dictionary-name.description");
		info->responses.at(Status::CODE_200).addExample("success", responseExample());
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-dict-name",
		queryDictionaryNames, DictNameQuery, execQueryDictionaryNames(query));
private:
	static DictionaryNameListJsonVO::Wrapper execQueryDictionaryNames(const DictNameQuery::Wrapper& query);
	static DictionaryNameListJsonVO::Wrapper responseExample();
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_DICTIONARY_NAME_CONTROLLER_