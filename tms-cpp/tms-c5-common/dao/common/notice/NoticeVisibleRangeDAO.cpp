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
#include "NoticeVisibleRangeDAO.h"

namespace
{
    class NoticeVisibleRangeMapper : public Mapper<PtrNoticeVisibleRangeDO>
    {
    public:
        PtrNoticeVisibleRangeDO mapper(ResultSet* rs) const override
        {
            auto data = std::make_shared<NoticeVisibleRangeDO>();
            data->setNoticeId(rs->getInt64("notice_id"));
            data->setDataType(rs->getInt("data_type"));
            data->setDataId(rs->getInt64("data_id"));
            data->setCreateTime(rs->getString("create_time"));
            return data;
        }
    };
}

std::list<PtrNoticeVisibleRangeDO> NoticeVisibleRangeDAO::queryByNoticeId(int64_t noticeId)
{
    const std::string sql = "SELECT notice_id,data_type,data_id,create_time FROM t_notice_visible_range WHERE notice_id=?";
    return sqlSession->executeQuery<PtrNoticeVisibleRangeDO>(sql, NoticeVisibleRangeMapper(), "%ll", noticeId);
}
