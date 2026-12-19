#pragma once

#ifndef _FILEDOWNLOAD_DTO_H_
#define _FILEDOWNLOAD_DTO_H_

#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 添加文件表单数据
 */
class FileAddFormDTO : public oatpp::DTO
{
	DTO_INIT(FileAddFormDTO, DTO);
	// 文件名
	API_DTO_FIELD_DEFAULT(String, filename, ZH_WORDS_GETTER("file.field.filename"));
	// 文件类型编码
	API_DTO_FIELD_REQUIRE(String, fileType, ZH_WORDS_GETTER("file.field.ft"), true);
	// 文件存储类型编码
	API_DTO_FIELD_REQUIRE(String, saveType, ZH_WORDS_GETTER("file.field.st"), true);
	// 备注
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("file.field.remark"));
};

/**
 * 完整文件数据存储模型
 */
class FileDTO : public FileAddFormDTO
{
	DTO_INIT(FileDTO, FileAddFormDTO);
	// 唯一标识
	API_DTO_FIELD_REQUIRE(String, id, ZH_WORDS_GETTER("file.field.id"), true);
	// 保存路径
	API_DTO_FIELD_REQUIRE(String, savePath, ZH_WORDS_GETTER("file.field.path"), true);
	// 数据状态
	API_DTO_FIELD_DEFAULT(Int32, status, ZH_WORDS_GETTER("file.field.status"));
	// 文件类型名称
	API_DTO_FIELD_DEFAULT(String, fileTypeName, ZH_WORDS_GETTER("file.field.ftn"));
	// 文件存储类型名称
	API_DTO_FIELD_DEFAULT(String, saveTypeName, ZH_WORDS_GETTER("file.field.stn"));
};

/**
 * editor图片信息传输数据对象
 */
class EditorImageDTO : public oatpp::DTO
{
	DTO_INIT(EditorImageDTO, DTO);
	// 图片src
	API_DTO_FIELD(String, url, ZH_WORDS_GETTER("file.field.img-url"), true, {});
	// 图片文字描述
	API_DTO_FIELD_DEFAULT(String, alt, ZH_WORDS_GETTER("file.field.img-alt"));
	// 图片链接地址
	API_DTO_FIELD_DEFAULT(String, href, ZH_WORDS_GETTER("file.field.img-href"));
public:
	EditorImageDTO() {}
	EditorImageDTO(String url, String alt = "", String href = "")
	{
		this->url = url;
		this->alt = alt;
		this->href = href;
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_FILEDOWNLOAD_DTO_H_