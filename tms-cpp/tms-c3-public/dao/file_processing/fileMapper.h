#pragma once
#ifndef _FILEMAPPER_H_
#define _FILEMAPPER_H_

#include "Mapper.h"
#include "../../domain/do/FileDO.h"

// Result mapper of the file metadata query.
class PtrFileMapper : public Mapper<PtrFileDO>
{
public:
	PtrFileDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<FileDO>();
		data->setFileId(resultSet->getUInt64("file_id"));
		data->setFileName(GetText(resultSet, "file_name"));
		data->setFileSize(resultSet->getInt("file_size"));
		data->setFileKey(resultSet->getString("file_key"));
		data->setFileType(resultSet->getString("file_type"));
		data->setCreatorId(resultSet->getUInt64("creator_id"));
		data->setCreatorName(GetText(resultSet, "creator_name"));
		data->setCreateTime(GetText(resultSet, "create_time"));
		data->setUpdateTime(GetText(resultSet, "update_time"));
		return data;
	}
private:
	// Read a nullable text column and normalize NULL to an empty string.
	static std::string GetText(ResultSet* resultSet, const char* columnLabel)
	{
		if (resultSet->isNull(columnLabel))
			return "";
		return resultSet->getString(columnLabel);
	}
};

#endif // !_FILEMAPPER_H_
