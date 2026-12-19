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
#ifndef _COMMONVO_
#define _COMMONVO_

#include "../GlobalInclude.h"
#include "../dto/CommonDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class LoadingListVO : public oatpp::DTO {
	DTO_INIT(LoadingListVO, DTO);
	API_DTO_FIELD_DEFAULT(Int64, waybill_id, ZH_WORDS_GETTER("common.field.waybill_id"));
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("common.filed.type"));
	API_DTO_FIELD_DEFAULT(Float64, load_pound_list_quantity, ZH_WORDS_GETTER("common.filed.load_pound_list_quantity"));
	API_DTO_FIELD_DEFAULT(Float64, unload_pound_list_quantity, ZH_WORDS_GETTER("common.filed.unload_pound_list_quantity"));
	API_DTO_FIELD_DEFAULT(Int64, attachment_count, ZH_WORDS_GETTER("common.filed.attachment_count"));
	API_DTO_FIELD_DEFAULT(Int64, scene_attachment_count, ZH_WORDS_GETTER("common.filed.scene_attachment_count"));
	API_DTO_FIELD_DEFAULT(Int64, pound_list_attachment_count, ZH_WORDS_GETTER("common.filed.pound_list_attachment_count"));
	API_DTO_FIELD_DEFAULT(String, create_time, ZH_WORDS_GETTER("common.filed.create_time"));
};

class LoadingVO : public oatpp::DTO {
	DTO_INIT(LoadingVO, DTO);
	API_DTO_FIELD_DEFAULT(Int64, waybill_id, ZH_WORDS_GETTER("common.field.waybill_id"));
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("common.filed.type"));
	API_DTO_FIELD_DEFAULT(String, create_time, ZH_WORDS_GETTER("common.filed.create_time"));
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("common.filed.attachment"));
	API_DTO_FIELD_DEFAULT(String, scene_attachment, ZH_WORDS_GETTER("common.filed.scene_attachment"));
	API_DTO_FIELD_DEFAULT(Float64, load_pound_list_quantity, ZH_WORDS_GETTER("common.filed.load_pound_list_quantity"));
	API_DTO_FIELD_DEFAULT(Float64, unload_pound_list_quantity, ZH_WORDS_GETTER("common.filed.unload_pound_list_quantity"));
};

class Edit_loadingVO : public LoadingListVO {
	DTO_INIT(Edit_loadingVO, LoadingListVO);
	API_DTO_FIELD_DEFAULT(String, location, ZH_WORDS_GETTER("common.filed.location"));
	API_DTO_FIELD_DEFAULT(Float64, latitude, ZH_WORDS_GETTER("common.filed.latitude"));
	API_DTO_FIELD_DEFAULT(Float64, longitude, ZH_WORDS_GETTER("common.filed.longitude"));
};

class ADD_UnloadingVO : public oatpp::DTO {
	DTO_INIT(ADD_UnloadingVO, DTO);
	API_DTO_FIELD_DEFAULT(Int64, waybill_id, ZH_WORDS_GETTER("common.field.waybill_id"));
	API_DTO_FIELD_DEFAULT(Int32, type, ZH_WORDS_GETTER("common.filed.type"));
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("common.filed.attachment"));
	API_DTO_FIELD_DEFAULT(String, scene_attachment, ZH_WORDS_GETTER("common.filed.scene_attachment"));
	API_DTO_FIELD_DEFAULT(String, pound_list_attachment, ZH_WORDS_GETTER("common.filed.pound_list_attachment"));
	API_DTO_FIELD_DEFAULT(String, location, ZH_WORDS_GETTER("common.filed.location"));
	API_DTO_FIELD_DEFAULT(Float64, latitude, ZH_WORDS_GETTER("common.filed.latitude"));
	API_DTO_FIELD_DEFAULT(Float64, longitude, ZH_WORDS_GETTER("common.filed.longitude"));
	API_DTO_FIELD_DEFAULT(Float64, load_pound_list_quantity, ZH_WORDS_GETTER("common.filed.load_pound_list_quantity"));
	API_DTO_FIELD_DEFAULT(Float64, unload_pound_list_quantity, ZH_WORDS_GETTER("common.filed.unload_pound_list_quantity"));
	API_DTO_FIELD_DEFAULT(String, load_time, ZH_WORDS_GETTER("common.filed.load_time"));
	API_DTO_FIELD_DEFAULT(String, unload_time, ZH_WORDS_GETTER("common.filed.unload_time"));
};

class LoadingJsonVO : public JsonVO<LoadingVO::Wrapper> {
	DTO_INIT(LoadingJsonVO, JsonVO<oatpp::List<LoadingVO::Wrapper>>);
};

class LoadingListJsonVO : public JsonVO<oatpp::List<LoadingListVO::Wrapper>> {
	DTO_INIT(LoadingListJsonVO, JsonVO<oatpp::List<LoadingListVO::Wrapper>>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_COMMONVO_
