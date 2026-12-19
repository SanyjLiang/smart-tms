/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/30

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
#pragma once
#include "jdbc/cppconn/resultset.h"
#include "oatpp/core/Types.hpp"

namespace platformdb {

inline oatpp::String readString(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return nullptr;
    return row.getString(column).asStdString();
}

inline oatpp::Int64 readInt64(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return nullptr;
    return row.getInt64(column);
}

inline oatpp::Int32 readInt32(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return nullptr;
    return row.getInt(column);
}

inline oatpp::UInt32 readUInt32(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return nullptr;
    return row.getUInt(column);
}

inline oatpp::Boolean readBoolean(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return nullptr;
    return row.getBoolean(column);
}

inline oatpp::Float64 readFloat64(sql::ResultSet& row, const char* column)
{
    if (row.isNull(column)) return nullptr;
    return static_cast<double>(row.getDouble(column));
}

} // namespace platformdb
