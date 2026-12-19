/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 10:58:42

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
#include"noticeService.h"
#include"../dao/noticeDAO.h"
// 分页查询所有数据
noticePageDTO::Wrapper noticeService::listAll(const noticePageQuery::Wrapper& query, const PayloadDTO& payload) {
	auto pageDto = noticePageDTO::createShared();
	pageDto->pageIndex = query->pageIndex;
	pageDto->pageSize = query->pageSize;
	//查询总条数
	noticeDAO dao;
	uint64_t count = dao.count(query,payload);
	if (count <= 0) {
		return pageDto;
	}
	pageDto->total = count;
	pageDto->pages = (count + *(pageDto->pageSize) - 1) / *(pageDto->pageSize);
	//组装数据
	auto res = dao.selectWithPage(query, payload);
	for (auto& noticedo : res) {
		auto dto = noticeListDTO::createShared();
		dto->noticeId = noticedo.getNoticeId();
		dto->title = noticedo.getTitle().c_str();
		dto->noticeTypeId = (v_uint64) noticedo.getNoticeTypeId();
		dto->publishTime = noticedo.getPublishTime().c_str();
		dto->author = noticedo.getAuthor().c_str();
		pageDto->addData(dto);
	}
	return pageDto;
}
// 通过ID查询单个数据
noticeDTO::Wrapper noticeService::getById(const noticeQuery::Wrapper& query, const PayloadDTO& payload, const std::string& clientIp, const std::string& userAgent) {
	noticeDAO dao;
	auto dto = noticeDTO::createShared();
	auto noticedo = dao.selectById(query,payload,clientIp,userAgent);
	if (!noticedo) {
		return dto;
	}
	dto->noticeId = noticedo->getNoticeId();
	dto->title = noticedo->getTitle().c_str();
	dto->noticeTypeId = (v_uint64) noticedo->getNoticeTypeId();
	dto->publishTime = noticedo->getPublishTime().c_str();
	dto->author = noticedo->getAuthor().c_str();
	dto->contentText = noticedo->getContentText().c_str();
	dto->attachment = noticedo->getAttachment().c_str();
	return dto;
}