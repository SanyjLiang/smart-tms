#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/12/12 22:00:00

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
#ifndef _FEEDBACK_SERVICE_
#define _FEEDBACK_SERVICE_

#include "domain/dto/my/FeedbackSubmitDTO.h"
#include "domain/dto/my/ContactCustomerSubmitDTO.h"
#include "domain/dto/PayloadDTO.h"
#include <string>

/**
 * Business logic of feedback and contact customer interfaces.
 */
class FeedbackService
{
public:
	/**
	 * Save one feedback.
	 * @return generated feedback id as string
	 * @throws std::invalid_argument when the login user is invalid
	 * @throws std::runtime_error when the database operation fails
	 */
	std::string submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload);

	/**
	 * Save one contact customer message, stored in the feedback table.
	 * @return generated feedback id as string
	 */
	std::string submitContactMessage(const ContactCustomerSubmitDTO::Wrapper& dto, const PayloadDTO& payload);

private:
	// Insert one feedback row and return the generated id as string.
	std::string insertFeedback(const std::string& content, const std::string& attachment,
		const PayloadDTO& payload);
};

#endif // !_FEEDBACK_SERVICE_
