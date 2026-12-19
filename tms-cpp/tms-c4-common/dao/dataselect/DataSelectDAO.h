/*
 Copyright Zero One Star. All rights reserved.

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

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

// 仅承载查询所需列
struct DataSelectCategoryRow {
    std::int64_t id;
    std::string name;
    std::int32_t costType;
    std::int32_t payMode;
    std::int32_t sort;
};

struct DataSelectOilCardRow {
    std::int64_t id;
    std::string cardNo;
};

struct DataSelectBankCardRow {
    std::int64_t id;
    std::string bankName;
};

class DataSelectDbUnavailable : public std::runtime_error {
public:
    DataSelectDbUnavailable() : std::runtime_error("Database unavailable") {}
};

class DataSelectDbQueryFailed : public std::runtime_error {
public:
    DataSelectDbQueryFailed() : std::runtime_error("Database query failed") {}
};

// 返回原始行数据；不生成前端标签，也不处理 HTTP 响应。
class DataSelectDAO {
public:
    virtual ~DataSelectDAO() = default;
    virtual std::vector<DataSelectCategoryRow> listCategories(std::int32_t costType, std::int32_t payMode, const std::string& keywords) const;
    virtual std::vector<DataSelectOilCardRow> listOilCards(std::int64_t driverId, std::uint64_t enterpriseId) const;
    virtual std::vector<DataSelectBankCardRow> listBankCards(std::int64_t driverId) const;
};
