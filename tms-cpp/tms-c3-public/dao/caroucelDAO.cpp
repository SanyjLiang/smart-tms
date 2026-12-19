/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 14:26:52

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
#include "stdafx.h"
#include "caroucelDAO.h"
#include "caroucelMapper.h"

std::list<PicDO> caroucelDAO::selectByApptype(const caroucelQuery::Wrapper& query, const PayloadDTO& payload) {

	string sql = "SELECT pic_id,title,img_key,seq FROM t_pic WHERE type=? AND enterprise_id=? AND enable_flag=1 AND "
		"NOW()>=start_time AND NOW()<=end_time "
		"ORDER BY seq ASC;";
	// 轮播图类型可选，未传时默认 1（平台端）
	const int32_t type = query->type ? *(query->type) : 1;
	return sqlSession->
		executeQuery<PicDO>(sql, caroucelMapper(), "%i%ll", type, payload.getEnterpriseId());
}