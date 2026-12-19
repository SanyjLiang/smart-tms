/*
 Copyright Zero One Star. All rights reserved.

 @Author: dev
 @Date: 2026/11/23 15:00:00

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
#include "DeleteTrailerController.h"
#include "service/yirihuaqi/DeleteTrailerService.h"

/**
 * Convert the operator id carried by the token into a number, return 0 when it is not numeric.
 */
static uint64_t parseOperatorId(const std::string& text)
{
	uint64_t value = 0;
	for (char one : text)
	{
		if (one < '0' || one > '9')
			return 0;
		value = value * 10 + static_cast<uint64_t>(one - '0');
	}
	return value;
}

NoDataJsonVO::Wrapper DeleteTrailerController::execRemoveTrailer(const DeleteTrailerDTO::Wrapper& dto, const PayloadDTO& payload)
{
	// Create the response object
	auto jvo = NoDataJsonVO::createShared();

	// Parameter validation
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(RS_PARAMS_INVALID);
		jvo->message = errmsg;
		return jvo;
	}

	// Collect the valid ids
	std::list<std::string> trailerIds;
	for (auto one : *dto->ids.get())
	{
		trailerIds.push_back(one.getValue(""));
	}

	// The caller must belong to an enterprise, otherwise the data scope cannot be limited
	const uint64_t enterpriseId = static_cast<uint64_t>(payload.getEnterpriseId());
	if (enterpriseId == 0)
	{
		jvo->init(RS_PARAMS_INVALID);
		jvo->message = "enterprise information is missing";
		return jvo;
	}

	DeleteTrailerService service;
	// Reject the whole request when any target is missing, deleted or owned by another enterprise
	if (service.countActive(trailerIds, enterpriseId) != static_cast<uint64_t>(trailerIds.size()))
	{
		jvo->init(RS_PARAMS_INVALID);
		jvo->message = "trailer does not exist, has been deleted or is not in your enterprise";
		return jvo;
	}

	// Execute the soft delete and record the operator
	const uint64_t userId = parseOperatorId(payload.getId());
	const std::string userName = payload.getUsername();
	int rows = service.removeTrailers(trailerIds, enterpriseId, userId, userName);
	if (rows <= 0)
	{
		jvo->init(RS_FAIL);
		jvo->message = "delete trailer failed";
		return jvo;
	}

	// Response the result
	jvo->init(RS_SUCCESS);
	return jvo;
}
