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
#include "stdafx.h"
#include "NoticeDAO.h"
#include "NoticeMapper.h"
#include "NoticeDetailMapper.h"

std::string NoticeDAO::buildCondition(
    const NoticeQuery::Wrapper& query,
    SqlParams& params)
{
    SQLPARAMS_PUSH(
        params,
        "i",
        std::int32_t,
        query->noticePushType.getValue(0)
    );

    std::string condition =
        " WHERE n.deleted_flag = 0"
        " AND n.publish_time < NOW()"
        " AND n.notice_push_type = ?";
    if (query->title && !query->title->empty()) {
        condition += " AND n.title LIKE ?";
        SQLPARAMS_PUSH(params, "s", std::string, "%" + *query->title + "%");
    }
    if (query->noticeTypeId) {
        condition += " AND n.notice_type_id = ?";
        SQLPARAMS_PUSH(params, "ull", std::uint64_t, query->noticeTypeId.getValue(0));
    }
    return condition;
}

uint64_t NoticeDAO::count(const NoticeQuery::Wrapper& query)
{
    if (!query)
    {
        return 0;
    }

    SqlParams params;
    const std::string sql =
        "SELECT COUNT(*) FROM t_notice n" +
        buildCondition(query, params);

    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrNoticeDO> NoticeDAO::selectWithPage(
    const NoticeQuery::Wrapper& query)
{
    if (!query)
    {
        return {};
    }

    const auto pageIndex = query->pageIndex.getValue(1);
    const auto pageSize = query->pageSize.getValue(10);
    if (pageIndex == 0 || pageSize == 0)
    {
        return {};
    }

    const auto offset = (pageIndex - 1) * pageSize;

    SqlParams params;
    std::string sql =
        "SELECT n.notice_id, n.title, n.publish_time, n.notice_type_id, n.author "
        "FROM t_notice n";

    sql += buildCondition(query, params);
    sql +=
        " ORDER BY n.publish_time DESC, n.notice_id DESC "
        "LIMIT ?, ?";

    SQLPARAMS_PUSH(
        params,
        "ull",
        std::uint64_t,
        offset
    );
    SQLPARAMS_PUSH(
        params,
        "ull",
        std::uint64_t,
        pageSize
    );

    return sqlSession->executeQuery<PtrNoticeDO>(
        sql,
        NoticeMapper(),
        params
    );
}

PtrNoticeDO NoticeDAO::selectDetailById(std::uint64_t noticeId)
{
    if (noticeId <= 0)
    {
        return nullptr;
    }

    const std::string sql =
        "SELECT n.notice_id, n.title, n.publish_time, "
        "n.author, n.notice_type_id, n.attachment, n.content_text "
        "FROM t_notice n "
        "WHERE n.notice_id = ? "
        "AND n.deleted_flag = 0 "
        "AND n.publish_time < NOW() "
        "LIMIT 1";

    SqlParams params;
    SQLPARAMS_PUSH(params, "ull", std::uint64_t, noticeId);
    return sqlSession->executeQueryOne<PtrNoticeDO>(
        sql,
        NoticeDetailMapper(),
        params
    );
}
