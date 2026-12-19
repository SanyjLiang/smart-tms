/*
 Copyright Zero One Star. All rights reserved.

 @Author: Youmingbigan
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
#include "PicDAO.h"

namespace
{
    class PicMapper : public Mapper<PicDAO::PicRow>
    {
    public:
        PicDAO::PicRow mapper(ResultSet* rs) const override
        {
            PicDAO::PicRow row;
            row.picId = rs->getUInt64("pic_id");
            row.title = rs->getString("title");
            row.imgKey = rs->getString("img_key");
            row.sequence = rs->getInt("seq");
            return row;
        }
    };
}

std::list<PicDAO::PicRow> PicDAO::queryActive(int type, int64_t enterpriseId)
{
    const std::string sql =
        "SELECT pic_id, title, img_key, seq FROM t_pic "
        "WHERE enterprise_id=? AND type=? AND enable_flag=1 "
        "AND start_time<=NOW() AND end_time>=NOW() ORDER BY seq ASC, pic_id ASC";
    return sqlSession->executeQuery<PicRow>(sql, PicMapper(), "%ll%i", enterpriseId, type);
}
