#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/12/01 17:39:36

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
#ifndef PIC_DTO_H
#define PIC_DTO_H

#include "domain/GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

// One carousel image.
class PicDTO : public oatpp::DTO
{
    DTO_INIT(PicDTO, DTO);
    API_DTO_FIELD_REQUIRE(UInt64, picId, ZH_WORDS_GETTER("pic.field.picId"), true);
    API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("pic.field.title"), true);
    API_DTO_FIELD_REQUIRE(String, imageUrl, ZH_WORDS_GETTER("pic.field.imageUrl"), true);
    API_DTO_FIELD_REQUIRE(Int32, sequence, ZH_WORDS_GETTER("pic.field.sequence"), true);
};

class PicListDTO : public oatpp::DTO
{
    DTO_INIT(PicListDTO, DTO);
    API_DTO_FIELD(List<PicDTO::Wrapper>, rows, ZH_WORDS_GETTER("pic.field.rows"), false,
        List<PicDTO::Wrapper>::createShared());
};

#include OATPP_CODEGEN_END(DTO)

#endif // !PIC_DTO_H
