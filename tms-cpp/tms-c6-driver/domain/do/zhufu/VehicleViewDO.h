#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhufu
 @Date: 2026/12/02 10:00:00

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
#ifndef _VEHICLE_VIEW_DO_
#define _VEHICLE_VIEW_DO_
#include <cstdint>
#include <string>

/**
 * Vehicle list view object.
 * Not a table mapping: it holds the list columns of t_vehicle plus the
 * trailer plate number joined from t_vehicle.bracket_id (ViewDO, see 004 note).
 */
class VehicleViewDO
{
private:
	// vehicle id
	std::int64_t vehicleId = 0;
	// plate number
	std::string vehicleNumber;
	// joined trailer plate number
	std::string trailerPlateNo;
	// vehicle type
	std::string vehicleType;
	// owner
	std::string owner;
	// business mode
	int businessMode = 0;
	// audit status
	int auditStatus = 0;
public:
	std::int64_t getVehicleId() const { return vehicleId; }
	void setVehicleId(std::int64_t value) { vehicleId = value; }
	const std::string& getVehicleNumber() const { return vehicleNumber; }
	void setVehicleNumber(const std::string& value) { vehicleNumber = value; }
	const std::string& getTrailerPlateNo() const { return trailerPlateNo; }
	void setTrailerPlateNo(const std::string& value) { trailerPlateNo = value; }
	const std::string& getVehicleType() const { return vehicleType; }
	void setVehicleType(const std::string& value) { vehicleType = value; }
	const std::string& getOwner() const { return owner; }
	void setOwner(const std::string& value) { owner = value; }
	int getBusinessMode() const { return businessMode; }
	void setBusinessMode(int value) { businessMode = value; }
	int getAuditStatus() const { return auditStatus; }
	void setAuditStatus(int value) { auditStatus = value; }
};
#endif // !_VEHICLE_VIEW_DO_
