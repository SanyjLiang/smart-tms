#pragma once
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
#ifndef C4_COMMON_NOTICE_DETAIL_MAPPER_H
#define C4_COMMON_NOTICE_DETAIL_MAPPER_H

#include "Mapper.h"
#include "domain/do/chuishen/NoticeDO.h"

class NoticeDetailMapper final : public Mapper<PtrNoticeDO>
{
public:
    PtrNoticeDO mapper(ResultSet* resultSet) const override
    {
        auto data = std::make_shared<NoticeDO>();
        data->setNoticeId(resultSet->getInt64("notice_id"));
        data->setTitle(
            resultSet->getString("title").asStdString()
        );
        data->setPublishTime(
            resultSet->getString("publish_time").asStdString()
        );

        if (!resultSet->isNull("author"))
        {
            data->setAuthor(
                resultSet->getString("author").asStdString()
            );
        }

        data->setContentText(
            resultSet->getString("content_text").asStdString()
        );
        data->setNoticeTypeId(resultSet->getInt64("notice_type_id"));
        if (!resultSet->isNull("attachment")) data->setAttachment(resultSet->getString("attachment").asStdString());
        return data;
    }
};

#endif // C4_COMMON_NOTICE_DETAIL_MAPPER_H
