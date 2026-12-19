#pragma once

#ifndef _FILE_DOWNLOAD_QUERY_
#define _FILE_DOWNLOAD_QUERY_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 文件下载查询条件
 */
class FileDownloadQuery : public oatpp::DTO
{
	DTO_INIT(FileDownloadQuery, DTO);

	// 文件key
	API_DTO_FIELD_REQUIRE(
		String,
		fileKey,
		ZH_WORDS_GETTER("FILE.download.query.fileKey"),
		true
	);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FILE_DOWNLOAD_QUERY_
