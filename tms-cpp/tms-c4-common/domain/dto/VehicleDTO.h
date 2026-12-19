#pragma once
#ifndef _VEHICLE_DTO_
#define _VEHICLE_DTO_
#include "../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)
/**
 * 示例分页传输对象
 */
class VehicleListDTO : public oatpp::DTO
{
	DTO_INIT(VehicleListDTO, DTO);
	//车辆编号
	API_DTO_FIELD_DEFAULT(UInt64, vehicleId, ZH_WORDS_GETTER("vehicle.field.vehicleid"));
	// 车牌号
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("vehicle.field.vehicleNumber"));
	// 挂车车牌号
	// 车辆类型
	// 所属人
	// 关联司机
	//审核状态

};

/**
 * 示例分页传输对象
 */
class VehiclePageDTO : public PageDTO<VehicleListDTO::Wrapper>
{
	DTO_INIT(VehiclePageDTO, PageDTO<VehicleListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_VEHICLE_DTO_