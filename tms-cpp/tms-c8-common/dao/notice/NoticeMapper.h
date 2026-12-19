#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: mooon
 @Date: 2026/11/25 18:00:00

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
#ifndef _NOTICE_MAPPER_H_
#define _NOTICE_MAPPER_H_

#include "Mapper.h"
#include "domain/do/notice/NoticeDO.h"

class NoticeMapper : public Mapper<PtrNoticeDO>
{
public:
    explicit NoticeMapper(bool includeContent = false) : includeContent(includeContent) {}

    PtrNoticeDO mapper(ResultSet* row) const override
    {
        auto notice = make_shared<NoticeDO>();
        notice->setNoticeId(row->getUInt64("notice_id"));
        notice->setTitle(row->getString("title"));
        notice->setNoticeTypeId(row->getUInt64("notice_type_id"));
        notice->setPublishTime(row->getString("publish_time"));
        if (!row->isNull("author")) {
            notice->setAuthor(string(row->getString("author")));
        }
        if (includeContent) {
            notice->setContentText(string(row->getString("content_text")));
            if (!row->isNull("attachment")) {
                notice->setAttachment(string(row->getString("attachment")));
            }
        }
        return notice;
    }

private:
    bool includeContent;
};

#endif // !_NOTICE_MAPPER_H_
