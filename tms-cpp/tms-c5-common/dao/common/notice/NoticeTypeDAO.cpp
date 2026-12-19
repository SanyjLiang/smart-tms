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
#include "NoticeTypeDAO.h"

namespace
{
    class NoticeTypeMapper : public Mapper<PtrNoticeTypeDO>
    {
    public:
        PtrNoticeTypeDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<NoticeTypeDO>();
            data->setNoticeTypeId(rs->getInt64("notice_type_id"));
            data->setNoticeTypeName(rs->getString("notice_type_name"));
            data->setCreateTime(rs->getString("create_time"));
            data->setUpdateTime(rs->getString("update_time"));
            return data;
        }
    };
}

PtrNoticeTypeDO NoticeTypeDAO::queryById(int64_t noticeTypeId)
{
    const std::string sql = "SELECT notice_type_id,notice_type_name,create_time,update_time FROM t_notice_type WHERE notice_type_id=?";
    return sqlSession->executeQueryOne<PtrNoticeTypeDO>(sql, NoticeTypeMapper(), "%ll", noticeTypeId);
}
