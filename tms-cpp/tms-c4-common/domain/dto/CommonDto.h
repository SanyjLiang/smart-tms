#pragma once
/*  Copyright Zero One Star. All rights reserved.
  @Author: awei
  @Date: 2022/10/25 11:34:14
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
#ifndef _COMMONDTO_
#define _COMMONDTO_

#include "../GlobalInclude.h"
#include "../vo/CommonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

 /**
  * 用于用户新增装卸货
  */
class ADD_loadingDTO : public oatpp::DTO {
	DTO_INIT(ADD_loadingDTO, DTO);
	//运单号（改成Int64）
	API_DTO_FIELD_DEFAULT(Int64, waybill_id, ZH_WORDS_GETTER("common.field.waybill_id"));
	//类型
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("common.filed.type"));
	//凭证
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("common.filed.attachment"));
	//人车合影
	API_DTO_FIELD_DEFAULT(String, scene_attachment, ZH_WORDS_GETTER("common.filed.scene_attachment"));
	//磅单
	API_DTO_FIELD_DEFAULT(String, pound_list_attachment, ZH_WORDS_GETTER("common.filed.pound_list_attachment"));
	// 位置
	API_DTO_FIELD_DEFAULT(String, location, ZH_WORDS_GETTER("common.filed.location"));
	// 纬度
	API_DTO_FIELD_DEFAULT(Float64, latitude, ZH_WORDS_GETTER("common.filed.latitude"));
	// 经度
	API_DTO_FIELD_DEFAULT(Float64, longitude, ZH_WORDS_GETTER("common.filed.longitude"));
	//装货磅重
	API_DTO_FIELD_DEFAULT(Float64, load_pound_list_quantity, ZH_WORDS_GETTER("common.filed.load_pound_list_quantity"));
	//卸货磅重（修复你原来拼写错误 unload_pound_list_quantityy → unload_pound_list_quantity）
	API_DTO_FIELD_DEFAULT(Float64, unload_pound_list_quantity, ZH_WORDS_GETTER("common.filed.unload_pound_list_quantity"));
	// 装货计划时间（订单创建时填)
	API_DTO_FIELD_DEFAULT(String, load_time, ZH_WORDS_GETTER("common.filed.load_time"));
	// 卸货计划时间（订单创建时填)
	API_DTO_FIELD_DEFAULT(String, unload_time, ZH_WORDS_GETTER("common.filed.unload_time"));
};

//用于获取装卸货详情时使用
class LoadingDTO : public ADD_loadingDTO {
	DTO_INIT(LoadingDTO, ADD_loadingDTO);
	// 装卸货类型:1表示装货 2表示卸货
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("common.filed.type"));
	// 装卸货实际发生时间
	API_DTO_FIELD_DEFAULT(String, create_time, ZH_WORDS_GETTER("common.filed.create_time"));
	//装卸货详情还有人车合影照片,凭证(已经继承用上面的即可)
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_COMMONDTO_
