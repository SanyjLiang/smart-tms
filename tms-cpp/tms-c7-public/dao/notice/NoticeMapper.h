#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Esterlla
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

#include "Mapper.h"
#include "domain/do/notice/NoticeDO.h"

class NoticeMapper : public Mapper<PtrNoticeDO>
{
public:
    explicit NoticeMapper(bool includeDetail) : includeDetail(includeDetail) {}

    PtrNoticeDO mapper(ResultSet* row) const override
    {
        auto notice = std::make_shared<NoticeDO>();
        notice->setNoticeId(row->getInt64("notice_id"));
        notice->setNoticeTypeId(row->getInt64("notice_type_id"));
        notice->setTitle(row->getString("title").asStdString());
        notice->setPublishTime(row->getString("publish_time").asStdString());
        // 保留作者的 NULL 值，由业务层决定前端的展示方式。
        if (!row->isNull("author"))
        {
            notice->setAuthor(row->getString("author").asStdString());
        }
        if (includeDetail)
        {
            notice->setContentText(row->getString("content_text").asStdString());
            if (!row->isNull("attachment"))
            {
                notice->setAttachment(row->getString("attachment").asStdString());
            }
        }
        return notice;
    }

private:
    bool includeDetail;
};
