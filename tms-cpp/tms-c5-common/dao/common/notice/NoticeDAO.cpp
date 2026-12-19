/*
 Copyright Zero One Star. All rights reserved.

 @Author: Qiling
 @Date: 2026/11/28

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

namespace
{
    class NoticeMapper : public Mapper<PtrNoticeDO>
    {
    public:
        PtrNoticeDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<NoticeDO>();
            data->setNoticeId(rs->getInt64("notice_id"));
            data->setNoticeTypeId(rs->getInt64("notice_type_id"));
            data->setNoticePushType(rs->getInt("notice_push_type"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setTitle(rs->getString("title"));
            data->setAllVisibleFlag(rs->getBoolean("all_visible_flag"));
            data->setScheduledPublishFlag(rs->getBoolean("scheduled_publish_flag"));
            data->setPublishTime(rs->getString("publish_time"));
            data->setContentText(rs->getString("content_text"));
            data->setContentHtml(rs->getString("content_html"));
            data->setAttachment(rs->getString("attachment"));
            data->setPageViewCount(rs->getInt("page_view_count"));
            data->setUserViewCount(rs->getInt("user_view_count"));
            data->setSource(rs->getString("source"));
            data->setAuthor(rs->getString("author"));
            data->setDocumentNumber(rs->getString("document_number"));
            data->setDeletedFlag(rs->getBoolean("deleted_flag"));
            data->setCreateUserId(rs->getInt64("create_user_id"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };

    class NoticeEmployeeMapper : public Mapper<PtrNoticeEmployeeViewDO>
    {
    public:
        PtrNoticeEmployeeViewDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<NoticeEmployeeViewDO>();
            data->setNoticeId(rs->getInt64("notice_id"));
            data->setNoticeTypeId(rs->getInt64("notice_type_id"));
            data->setNoticePushType(rs->getInt("notice_push_type"));
            data->setEnterpriseId(rs->getInt64("enterprise_id"));
            data->setTitle(rs->getString("title"));
            data->setAllVisibleFlag(rs->getBoolean("all_visible_flag"));
            data->setScheduledPublishFlag(rs->getBoolean("scheduled_publish_flag"));
            data->setPublishTime(rs->getString("publish_time"));
            data->setContentText(rs->getString("content_text"));
            data->setContentHtml(rs->getString("content_html"));
            data->setAttachment(rs->getString("attachment"));
            data->setPageViewCount(rs->getInt("page_view_count"));
            data->setUserViewCount(rs->getInt("user_view_count"));
            data->setSource(rs->getString("source"));
            data->setAuthor(rs->getString("author"));
            data->setDocumentNumber(rs->getString("document_number"));
            data->setCreateUserId(rs->getInt64("create_user_id"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            data->setNoticeTypeName(rs->getString("notice_type_name"));
            data->setViewFlag(rs->getBoolean("view_flag"));
            return data;
        }
    };

    void appendVisibility(std::string& sql, SqlParams& params, int64_t employeeId, int64_t departmentId,
                          const std::list<int64_t>& departmentIds)
    {
        sql += " AND (n.all_visible_flag=1 OR EXISTS (SELECT 1 FROM t_notice_visible_range r "
               "WHERE r.notice_id=n.notice_id AND ((r.data_type=1 AND r.data_id=?)";
        SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);
        if (departmentId > 0 || !departmentIds.empty())
        {
            sql += " OR (r.data_type=2 AND r.data_id IN (";
            bool first = true;
            if (departmentId > 0)
            {
                sql += "?";
                SQLPARAMS_PUSH(params, "ll", int64_t, departmentId);
                first = false;
            }
            for (auto id : departmentIds)
            {
                if (id == departmentId)
                    continue;
                if (!first) sql += ",";
                sql += "?";
                SQLPARAMS_PUSH(params, "ll", int64_t, id);
                first = false;
            }
            sql += ")";
            sql += ")";
        }
        sql += ")))";
    }

    std::string buildFilter(const NoticeEmployeeQuery::Wrapper& query, int64_t enterpriseId, int64_t employeeId,
                            int64_t departmentId, const std::list<int64_t>& departmentIds, SqlParams& params)
    {
        std::string sql = " FROM t_notice n INNER JOIN t_notice_type nt ON nt.notice_type_id=n.notice_type_id "
                          "LEFT JOIN t_notice_view_record vr ON vr.notice_id=n.notice_id AND vr.employee_id=? "
                          "WHERE n.enterprise_id=? AND n.deleted_flag=0 AND n.notice_push_type=1 AND n.publish_time<=NOW()";
        SQLPARAMS_PUSH(params, "ll", int64_t, employeeId);
        SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
        appendVisibility(sql, params, employeeId, departmentId, departmentIds);
        if (query->keywords && !query->keywords->empty())
        {
            sql += " AND (n.title LIKE CONCAT('%',?,'%') OR n.author LIKE CONCAT('%',?,'%') OR n.document_number LIKE CONCAT('%',?,'%') OR n.source LIKE CONCAT('%',?,'%'))";
            const auto keyword = query->keywords.getValue({});
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
            SQLPARAMS_PUSH(params, "s", std::string, keyword);
        }
        if (query->title && !query->title->empty())
        {
            sql += " AND n.title LIKE CONCAT('%',?,'%')";
            SQLPARAMS_PUSH(params, "s", std::string, query->title.getValue({}));
        }
        if (query->noticeTypeId && query->noticeTypeId.getValue(0) > 0)
        {
            sql += " AND n.notice_type_id=?";
            SQLPARAMS_PUSH(params, "ll", int64_t, query->noticeTypeId.getValue(0));
        }
        if (query->publishTimeBegin && !query->publishTimeBegin->empty())
        {
            sql += " AND n.publish_time>=?";
            SQLPARAMS_PUSH(params, "s", std::string, query->publishTimeBegin.getValue({}) + " 00:00:00");
        }
        if (query->publishTimeEnd && !query->publishTimeEnd->empty())
        {
            sql += " AND n.publish_time<=?";
            SQLPARAMS_PUSH(params, "s", std::string, query->publishTimeEnd.getValue({}) + " 23:59:59");
        }
        if (query->notViewFlag && query->notViewFlag.getValue(false))
            sql += " AND vr.notice_id IS NULL";
        return sql;
    }
}

uint64_t NoticeDAO::countForEmployee(const NoticeEmployeeQuery::Wrapper& query, int64_t enterpriseId,
    int64_t employeeId, int64_t departmentId, const std::list<int64_t>& departmentIds)
{
    SqlParams params;
    const std::string sql = "SELECT COUNT(DISTINCT n.notice_id)" + buildFilter(query, enterpriseId, employeeId, departmentId, departmentIds, params);
    return sqlSession->executeQueryNumerical(sql, params);
}

std::list<PtrNoticeEmployeeViewDO> NoticeDAO::selectForEmployee(const NoticeEmployeeQuery::Wrapper& query,
    int64_t enterpriseId, int64_t employeeId, int64_t departmentId, const std::list<int64_t>& departmentIds)
{
    SqlParams params;
    std::string sql = "SELECT n.notice_id,n.notice_type_id,n.notice_push_type,n.enterprise_id,n.title,n.all_visible_flag,"
                      "n.scheduled_publish_flag,n.publish_time,n.content_text,n.content_html,n.attachment,n.page_view_count,"
                      "n.user_view_count,n.source,n.author,n.document_number,n.create_user_id,n.create_time,n.update_time,"
                      "nt.notice_type_name,(vr.notice_id IS NOT NULL) AS view_flag"
                      + buildFilter(query, enterpriseId, employeeId, departmentId, departmentIds, params) +
                      " ORDER BY n.publish_time DESC,n.notice_id DESC";
    sql += " LIMIT " + std::to_string((query->pageIndex.getValue(1) - 1) * query->pageSize.getValue(10)) + "," + std::to_string(query->pageSize.getValue(10));
    return sqlSession->executeQuery<PtrNoticeEmployeeViewDO>(sql, NoticeEmployeeMapper(), params);
}

PtrNoticeDO NoticeDAO::queryVisibleById(int64_t noticeId, int64_t enterpriseId, int64_t employeeId,
    int64_t departmentId, const std::list<int64_t>& departmentIds)
{
    SqlParams params;
    std::string sql = "SELECT n.* FROM t_notice n WHERE n.notice_id=? AND n.enterprise_id=? "
                      "AND n.deleted_flag=0 AND n.notice_push_type=1 AND n.publish_time<=NOW()";
    SQLPARAMS_PUSH(params, "ll", int64_t, noticeId);
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);
    appendVisibility(sql, params, employeeId, departmentId, departmentIds);
    return sqlSession->executeQueryOne<PtrNoticeDO>(sql, NoticeMapper(), params);
}

int NoticeDAO::incrementViewCount(int64_t noticeId, bool newUser)
{
    const std::string sql = newUser
        ? "UPDATE t_notice SET page_view_count=page_view_count+1,user_view_count=user_view_count+1 WHERE notice_id=?"
        : "UPDATE t_notice SET page_view_count=page_view_count+1 WHERE notice_id=?";
    return sqlSession->executeUpdate(sql, "%ll", noticeId);
}
