#pragma once
#ifndef _STRING_COLUMN_MAPPER_
#define _STRING_COLUMN_MAPPER_

#include "Mapper.h"
#include <string>

/**
 * 单列字符串映射器：取一个标量（货主简称、车牌号），不绑定任何 DO
 */
class StringColumnMapper : public Mapper<std::string>
{
	std::string column;
public:
	explicit StringColumnMapper(const std::string& column) : column(column) {}

	std::string mapper(ResultSet* resultSet) const override
	{
		return resultSet->getString(column);
	}
};

#endif // !_STRING_COLUMN_MAPPER_
