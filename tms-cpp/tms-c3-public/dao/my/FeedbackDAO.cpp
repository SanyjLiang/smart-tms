/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/11/30 22:00:00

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
#include "FeedbackDAO.h"

int FeedbackDAO::insertFeedback(FeedbackDO& data)
{
	// insert() only writes the fields that have values, so columns left empty keep their DB default.
	return insert(data);
}
