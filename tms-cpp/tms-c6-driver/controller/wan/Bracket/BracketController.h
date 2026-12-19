#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: wan
 @Date: 2026/11/18 16:49:34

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
#ifndef _BRACKETCONTROLLER_H_
#define _BRACKETCONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/wan/BracketVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("trailer.tag")

class BracketController : public oatpp::web::server::api::ApiController
{
	// ����������������
	API_ACCESS_DECLARE(BracketController);
public: 
	// ����ӿ�
	// ��ȡ�ҳ�����
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("bracket.query-one.summary"), queryOneBracket, BracketJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(Int64, "bracketId", ZH_WORDS_GETTER("bracket.field.bracket_id"), 1L, true);
	);
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/trailer/query-by-id", queryOneBracket, QUERY(Int64, bracketId), executeQueryOne(bracketId));

	// �����ҳ�
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("bracket.add-bracket.summary"), addBracket, NoDataJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_POST, "/trailer/add-trailer", addBracket, BODY_DTO(BracketAddDTO::Wrapper, dto), executeAdd(dto, authObject->getPayload()));

	// �޸Ĺҳ�
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("bracket.mod-bracket.summary"), modBracket, NoDataJsonVO::Wrapper, API_TAG);
	API_HANDLER_ENDPOINT_AUTH(API_M_PUT, "/trailer/modify-trailer", modBracket, BODY_DTO(BracketDTO::Wrapper, dto), executeModify(dto, authObject->getPayload()));

private: // ����ӿ�ִ�к���
	// ��ѯ����
	BracketJsonVO::Wrapper executeQueryOne(const Int64& bracketId);
	// �����ҳ�
	NoDataJsonVO::Wrapper executeAdd(const BracketAddDTO::Wrapper& dto, const PayloadDTO& payload);
	// �޸Ĺҳ�
	NoDataJsonVO::Wrapper executeModify(const BracketDTO::Wrapper& dto, const PayloadDTO& payload);

};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_BRACKETCONTROLLER_H_