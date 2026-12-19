#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 10:59:38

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
#ifndef _CAROUCEL_DTO_
#define _CAROUCEL_DTO_
#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 轮播图数据传输对象
 */
class caroucelDTO : public oatpp::DTO
{
	DTO_INIT(caroucelDTO, DTO);
	//图片编号
	API_DTO_FIELD_REQUIRE(UInt64, picId, ZH_WORDS_GETTER("caroucel.field.picId"), true);
	//图片标题
	API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("caroucel.field.title"), true);
	//图片访问地址
	API_DTO_FIELD_REQUIRE(String, imageUrl, ZH_WORDS_GETTER("caroucel.field.imageUrl"), true);
	//显示顺序
	API_DTO_FIELD_REQUIRE(Int32, sequence, ZH_WORDS_GETTER("caroucel.field.sequence"), true);
};
/**
 * 轮播图列表数据传输对象
 */
class caroucelListDTO : public oatpp::DTO
{
	DTO_INIT(caroucelListDTO, DTO);
	// 轮播图列表
	API_DTO_FIELD_DEFAULT(oatpp::List<Object<caroucelDTO>>, rows, ZH_WORDS_GETTER("caroucel.field.rows"));
};


#include OATPP_CODEGEN_END(DTO)
#endif // !_CAROUCEL_DTO
