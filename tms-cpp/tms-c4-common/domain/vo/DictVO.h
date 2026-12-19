/*
 完成者：George
 模块：tms-c4-common
 说明：接口文档阶段，只定义接口与数据结构，不实现 service / dao
*/

#pragma once
#include "domain/GlobalInclude.h"

#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// 字典项：唯一标识、编码、名称
class DictValueVO : public oatpp::DTO
{
	DTO_INIT(DictValueVO, oatpp::DTO);
    DTO_FIELD(oatpp::UInt64, dictValueId);

	// 字典值编码
	API_DTO_FIELD(oatpp::String, valueCode, ZH_WORDS_GETTER("dict.field.value-code"), true, "1");

	// 字典值名称
	API_DTO_FIELD(oatpp::String, valueName, ZH_WORDS_GETTER("dict.field.value-name"), true, "Loading");

	// 排序号
	API_DTO_FIELD(oatpp::Int32, sort, ZH_WORDS_GETTER("dict.field.sort"), false, 1);
};

// 字典名称列表响应
class DictValueListVO : public ListJsonVO<DictValueVO::Wrapper>
{
	DTO_INIT(DictValueListVO, ListJsonVO<DictValueVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)