#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c8-xiaohai
 @Date: 2026/11/25

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at
      https://www.apache.org/licenses/LICENSE-2.0
*/
#include "domain/dto/PayloadDTO.h"
#include "domain/dto/home/BannerDTO.h"

class HomeService {
public:
	// type: t_pic.type, 1 admin side / 2 driver side; defaults to 1 when absent
	BannerListDTO::Wrapper bannerList(const PayloadDTO& payload, const oatpp::Int32& type);
};
