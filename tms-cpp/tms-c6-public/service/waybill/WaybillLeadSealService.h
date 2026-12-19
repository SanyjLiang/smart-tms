#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: an
 @Date: 2026/12/13 10:00:00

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
#ifndef _WAYBILL_LEAD_SEAL_SERVICE_H_
#define _WAYBILL_LEAD_SEAL_SERVICE_H_

#include "domain/dto/PayloadDTO.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"

/**
 * Service of the waybill lead seal number.
 */
class WaybillLeadSealService
{
public:
	/**
	 * Modify the lead seal number of a waybill.
	 * @param dto request body
	 * @param payload token payload of the operator
	 * @return modified lead seal information
	 */
	ModifyLeadSealVO::Wrapper modifyLeadSeal(const ModifyLeadSealDTO::Wrapper& dto, const PayloadDTO& payload);
};
#endif // !_WAYBILL_LEAD_SEAL_SERVICE_H_
