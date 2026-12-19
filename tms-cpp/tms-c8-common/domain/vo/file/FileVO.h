#pragma once

#ifndef _FILE_VO_
#define _FILE_VO_

#include "../../GlobalInclude.h"
#include "domain/dto/file/FileDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FileUploadJsonVO : public JsonVO<FileUploadResultDTO::Wrapper>
{
    DTO_INIT(FileUploadJsonVO, JsonVO<FileUploadResultDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FILE_VO_
