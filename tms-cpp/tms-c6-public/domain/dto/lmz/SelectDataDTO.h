#pragma once
#ifndef _SELECT_DATA_DTO_H_
#define _SELECT_DATA_DTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class GetShipperNameDTO : public oatpp::DTO {
	DTO_INIT(GetShipperNameDTO, DTO)
	
	//ID
	API_DTO_FIELD_DEFAULT(Int64, shipperId, ZH_WORDS_GETTER("data-selection.field.shipperId")); 
	//简称
	API_DTO_FIELD_DEFAULT(String, shortName, ZH_WORDS_GETTER("dataSelect.field.shortName"));
	//姓名
	API_DTO_FIELD_DEFAULT(String, shipperName, ZH_WORDS_GETTER("dataSelect.field.shipperName"));



};

class GetShipperNamePageDTO : public PageDTO<GetShipperNameDTO::Wrapper>
{
	DTO_INIT(GetShipperNamePageDTO, PageDTO<GetShipperNameDTO::Wrapper>);
};

#endif
