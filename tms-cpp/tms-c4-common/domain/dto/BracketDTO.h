#pragma once
#ifndef _BRACKET_DTO_
#define _BRACKET_DTO_
#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
/**
 * 示例分页传输对象
 */
class BracketListDTO : public oatpp::DTO
{
	DTO_INIT(BracketListDTO, DTO);
	// 托架ID
	API_DTO_FIELD_DEFAULT(UInt64, bracketId, ZH_WORDS_GETTER("bracket.field.bracketId"));
	// 托架车牌号
	API_DTO_FIELD_DEFAULT(String, bracketNo, ZH_WORDS_GETTER("bracket.field.bracketNo"));
	// 型号
	API_DTO_FIELD_DEFAULT(String, bracketType, ZH_WORDS_GETTER("bracket.field.type"));
	// 所属人
	// 审核状态

};

/**
 * 示例分页传输对象
 */
class BracketPageDTO : public PageDTO<BracketListDTO::Wrapper>
{
	DTO_INIT(BracketPageDTO, PageDTO<BracketListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_BRACKET_DTO_