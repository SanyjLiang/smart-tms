#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:17:41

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
#ifndef _BRACKET_DTO_
#define _BRACKET_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 挂车新增数据传输对象
 */
class BracketAddDTO : public oatpp::DTO
{
	DTO_INIT(BracketAddDTO, DTO);

	// 经营方式 (必填，对应原型图红*)
	API_DTO_FIELD_DEFAULT(Int32, business_mode, ZH_WORDS_GETTER("bracket.field.business_mode"));
	// 速记码 (必填，对应原型图红*)
	API_DTO_FIELD_DEFAULT(String, shorthand_code, ZH_WORDS_GETTER("bracket.field.shorthand_code"));
	// 行驶证正本图
	API_DTO_FIELD_DEFAULT(String, driving_license_pic, ZH_WORDS_GETTER("bracket.field.driving_license_pic"));
	// 行驶证副本图
	API_DTO_FIELD_DEFAULT(String, driving_license_ectype_pic, ZH_WORDS_GETTER("bracket.field.driving_license_ectype_pic"));
	// 挂车车牌号 / 托架号 (必填，对应原型图红*)
	API_DTO_FIELD_DEFAULT(String, bracket_no, ZH_WORDS_GETTER("bracket.field.bracket_no"));
	// 实际所属人
	API_DTO_FIELD_DEFAULT(String, owner, ZH_WORDS_GETTER("bracket.field.owner"));
	// 使用性质
	API_DTO_FIELD_DEFAULT(String, nature, ZH_WORDS_GETTER("bracket.field.nature"));
	// 车辆识别代号
	API_DTO_FIELD_DEFAULT(String, vin, ZH_WORDS_GETTER("bracket.field.vin"));
	// 车辆类型 / 型号
	API_DTO_FIELD_DEFAULT(String, type, ZH_WORDS_GETTER("bracket.field.type"));
	// 车牌颜色
	API_DTO_FIELD_DEFAULT(Int32, plate_color_code, ZH_WORDS_GETTER("bracket.field.plate_color_code"));
	// 载重 (kg)
	API_DTO_FIELD_DEFAULT(Float64, tonnage, ZH_WORDS_GETTER("bracket.field.tonnage"));
	// 重量 (kg)
	API_DTO_FIELD_DEFAULT(Float64, weight, ZH_WORDS_GETTER("bracket.field.weight"));
	// 注册日期
	API_DTO_FIELD_DEFAULT(String, register_time, ZH_WORDS_GETTER("bracket.field.register_time"));
	// 发证日期
	API_DTO_FIELD_DEFAULT(String, issue_time, ZH_WORDS_GETTER("bracket.field.issue_time"));
};

/**
 * 挂车传输对象（用于修改或查询挂车信息时使用)
 */
class BracketDTO : public BracketAddDTO
{
	DTO_INIT(BracketDTO, BracketAddDTO);
	// 挂车id
	API_DTO_FIELD_DEFAULT(Int64, bracket_id, ZH_WORDS_GETTER("bracket.field.bracket_id"));
	// Manager ID, filled by the query interface only
	API_DTO_FIELD_DEFAULT(Int64, manager_id, ZH_WORDS_GETTER("bracket.field.manager_id"));
	// Audit status: 1 pending, 2 approved, 3 rejected
	API_DTO_FIELD_DEFAULT(Int32, audit_status, ZH_WORDS_GETTER("bracket.field.audit_status"));
};

/**
 * 挂车列表数据传输对象
 */
class BracketListDTO : public oatpp::DTO
{
	DTO_INIT(BracketListDTO, DTO);	
	// 挂车ID
	API_DTO_FIELD_DEFAULT(Int64, bracket_id, ZH_WORDS_GETTER("bracket.field.bracket_id"));
	// 挂车车牌号 / 托架号  
	API_DTO_FIELD_DEFAULT(String, bracket_no, ZH_WORDS_GETTER("bracket.field.bracket_no"));
	// 车辆类型 / 型号
	API_DTO_FIELD_DEFAULT(String, type, ZH_WORDS_GETTER("bracket.field.type"));
	// 实际所属人
	API_DTO_FIELD_DEFAULT(String, owner, ZH_WORDS_GETTER("bracket.field.owner"));
};

/**
 * 挂车分页数据传输对象
 */
class BracketPageDTO : public PageDTO<BracketListDTO::Wrapper>
{
	DTO_INIT(BracketPageDTO, PageDTO<BracketListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_Bracket_DTO_