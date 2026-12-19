#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 17:16:22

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
#ifndef _SERIAL_NUMBER_DAO_
#define _SERIAL_NUMBER_DAO_
#include "BaseDAO.h"

/**
 * Data access of table t_serial_number, the serial number generator.
 */
class SerialNumberDAO : public BaseDAO
{
private:
	// Replace [yyyy] [mm] [dd] [nnn...] of the format with real values
	std::string buildNumber(const std::string& format, long long number);
public:
	/**
	 * Generate the next serial number of the given generator.
	 * @param serialNumberId primary key of t_serial_number
	 * @return the generated number, empty string when the generator does not exist
	 */
	std::string nextNumber(uint64_t serialNumberId);
};
#endif // !_SERIAL_NUMBER_DAO_
