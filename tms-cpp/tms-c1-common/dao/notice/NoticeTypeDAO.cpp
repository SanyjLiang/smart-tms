/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "stdafx.h"
#include "NoticeTypeDAO.h"

class NoticeTypeNameMapper : public Mapper<std::string>
{
public:
    std::string mapper(ResultSet* resultSet) const override
    {
        return resultSet->getString(1);
    }
};

std::string NoticeTypeDAO::queryNameById(int64_t noticeTypeId)
{
    SqlParams params;
    SQLPARAMS_PUSH(params, "ll", int64_t, noticeTypeId);
    auto rows = sqlSession->executeQuery<std::string>(
        "SELECT notice_type_name FROM t_notice_type WHERE notice_type_id = ? LIMIT 1",
        NoticeTypeNameMapper(), params);
    return rows.empty() ? std::string("") : rows.front();
}