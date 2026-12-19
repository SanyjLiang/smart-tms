/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
 http://www.apache.org/licenses/LICENSE-2.0
 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "BannerDAO.h"
#include "BannerMapper.h"

/*
 * Same selection rule as the C8 deployment: type / enable flag / validity window,
 * ordered by seq. No enterprise filter is applied here so that both instances of
 * the tms-c8-common cluster return identical rows for the same request.
 */
std::list<t_picDO> BannerDAO::selectBanners(int type)
{
    return sqlSession->executeQuery<t_picDO>(
        "SELECT pic_id, title, img_key, seq FROM t_pic "
        "WHERE enable_flag = 1 AND type = ? "
        "AND start_time <= NOW() AND end_time >= NOW() ORDER BY seq ASC, pic_id ASC",
        BannerMapper(), "%i", type);
}
