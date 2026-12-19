#pragma once
#ifndef _FLEET_DTO_
#define _FLEET_DTO_
#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
/**
 * 示例分页传输对象
 */
class FleetListDTO : public oatpp::DTO
{
	DTO_INIT(FleetListDTO, DTO);
	//车队编号
	API_DTO_FIELD_DEFAULT(UInt64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetid"));
	// 车队名称
	API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("fleet.field.fleetName"));
	// 车队长名称
	API_DTO_FIELD_DEFAULT(String, captainName, ZH_WORDS_GETTER("fleet.field.captainName"));
	// 车队长联系方式
	//审核状态

};

/**
 * 示例分页传输对象
 */
class FleetPageDTO : public PageDTO<FleetListDTO::Wrapper>
{
	DTO_INIT(FleetPageDTO, PageDTO<FleetListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FLEET_DTO_