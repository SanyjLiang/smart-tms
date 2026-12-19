/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#pragma once

#include "domain/vo/DictVO.h"
#include "domain/query/dict/DictNameQuery.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("dict.tag")

// 数据字典接口
class DictController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(DictController);

public:
	API_DEF_ENDPOINT_INFO_AUTH(
		ZH_WORDS_GETTER("dict.query-name-list.summary"),
		queryDictNameList, DictValueListVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(DictNameQuery);
		info->description = ZH_WORDS_GETTER("dict.query-name-list.description");
		info->responses.at(Status::CODE_200).addExample("success", exampleDictNameList());
	);

	API_HANDLER_ENDPOINT_QUERY_AUTH(
		API_M_GET, "/app/common/data-selection/query-dict-name", queryDictNameList,
		DictNameQuery,
		execQueryDictNameList(query)
	);

private:
	static DictValueListVO::Wrapper execQueryDictNameList(const DictNameQuery::Wrapper& query);
	static DictValueListVO::Wrapper exampleDictNameList();
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)