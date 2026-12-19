/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/21 10:30:00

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
#include <iostream>

#include "FileController.h"
#include "../../../service/DuckGraham/file/FileService.h"

#include "oatpp/web/mime/multipart/PartList.hpp"
#include "oatpp/web/mime/multipart/Reader.hpp"
#include "oatpp/web/mime/multipart/InMemoryDataProvider.hpp"
#include "oatpp/web/protocol/http/incoming/Request.hpp"

#include <stdexcept>
#include <string>

namespace
{
	namespace multipart = oatpp::web::mime::multipart;

	// Smallest digit accepted as folderType
	bool parseFolderType(const std::string& text, int& folderType)
	{
		if (text.size() != 1 || text[0] < '0' || text[0] > '9') {
			return false;
		}
		folderType = text[0] - '0';
		return true;
	}
}

FileUploadJsonVO::Wrapper FileController::execUploadFile(
	const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
	const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
	auto result = FileUploadJsonVO::createShared();
	if (!authObject) {
		result->init(nullptr, RS_UNAUTHORIZED);
		return result;
	}

	oatpp::String file;
	std::string filename;
	int folderType = 0;
	try {
		const auto contentType = request->getHeader(oatpp::web::protocol::http::Header::CONTENT_TYPE);
		if (!contentType ||
			contentType->find("multipart/form-data") == std::string::npos) {
			result->init(nullptr, RS_CONTENT_TYPE_ERR);
			return result;
		}

		multipart::PartList parts(request->getHeaders());
		multipart::Reader reader(&parts);
		reader.setPartReader("file", multipart::createInMemoryPartReader(
			static_cast<v_io_size>(FileService::MAX_UPLOAD_BYTES) + 1));
		reader.setPartReader("folderType", multipart::createInMemoryPartReader(16));
		request->transferBody(&reader);

		const auto filePart = parts.getNamedPart("file");
		const auto folderPart = parts.getNamedPart("folderType");
		if (!filePart || !folderPart || !filePart->getPayload() || !folderPart->getPayload()) {
			throw std::invalid_argument("Expected one file and one folderType field");
		}
		file = filePart->getPayload()->getInMemoryData();
		filename = filePart->getFilename().getValue("");
		if (!parseFolderType(folderPart->getPayload()->getInMemoryData().getValue(""), folderType)) {
			throw std::invalid_argument("folderType must be a single digit");
		}
	}
	catch (const std::exception&) {
		result->init(nullptr, RS_PARAMS_INVALID);
		return result;
	}

	try {
		result->success(FileService().uploadFile(file, filename, folderType, authObject->getPayload()));
	}
	catch (const std::invalid_argument& error) {
		result->init(nullptr, RS_PARAMS_INVALID);
		result->message = error.what();
	}
	catch (const std::exception& error) {
		OATPP_LOGE("FileController", "File upload failed: %s", error.what());
		result->init(nullptr, RS_SERVER_ERROR);
		result->message = error.what();
	}
	return result;
}
