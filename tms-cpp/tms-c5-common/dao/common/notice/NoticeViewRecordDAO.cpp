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
#include "NoticeViewRecordDAO.h"

namespace
{
    class NoticeViewRecordMapper : public Mapper<PtrNoticeViewRecordDO>
    {
    public:
        PtrNoticeViewRecordDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<NoticeViewRecordDO>();
            data->setNoticeId(rs->getInt64("notice_id"));
            data->setEmployeeId(rs->getInt64("employee_id"));
            data->setPageViewCount(rs->getInt("page_view_count"));
            data->setFirstIp(rs->getString("first_ip"));
            data->setFirstUserAgent(rs->getString("first_user_agent"));
            data->setLastIp(rs->getString("last_ip"));
            data->setLastUserAgent(rs->getString("last_user_agent"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

PtrNoticeViewRecordDO NoticeViewRecordDAO::queryByNoticeAndEmployee(int64_t noticeId, int64_t employeeId)
{
    const std::string sql = "SELECT notice_id,employee_id,page_view_count,first_ip,first_user_agent,last_ip,last_user_agent,create_time,update_time "
                            "FROM t_notice_view_record WHERE notice_id=? AND employee_id=?";
    return sqlSession->executeQueryOne<PtrNoticeViewRecordDO>(sql, NoticeViewRecordMapper(), "%ll%ll", noticeId, employeeId);
}

int NoticeViewRecordDAO::insertViewRecord(const NoticeViewRecordDO& record)
{
    return insert(record);
}

int NoticeViewRecordDAO::updateViewRecord(const NoticeViewRecordDO& record)
{
    const std::string sql = "UPDATE t_notice_view_record SET page_view_count=?,last_ip=?,last_user_agent=?,update_time=? "
                            "WHERE notice_id=? AND employee_id=?";
    return sqlSession->executeUpdate(sql, "%i%s%s%s%ll%ll", record.getPageViewCount(),
        record.getLastIp(), record.getLastUserAgent(), record.getUpdateTime(),
        record.getNoticeId(), record.getEmployeeId());
}
