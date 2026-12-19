/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2023/02/20 16:29:31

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
#include "FileController.h"
#include "service/file/FileService.h"

FileJsonVO::Wrapper FileController::executeUploadFile(
	const std::shared_ptr<IncomingRequest>& request,
	const PayloadDTO& payload)
{
	// Initialize the multipart reader and part container.
	API_MULTIPART_INIT(container, reader);

	// Configure the multipart reader.
	API_MULTIPART_CONFIG_MEMO_DEFAULT(reader, -1);

	// Read the request body into the multipart container.
	request->transferBody(&reader);

	// Parse the binary file field and the optional folderType field.
	API_MULTIPART_PARSE_FILE_FIELD(container, "file", file);
	API_MULTIPART_PARSE_FORM_FIELD_STR(container, "folderType", folderTypeText);

	auto jvo = FileJsonVO::createShared();

	// Reject a missing or empty file.
	if (!partfile || !file || file->size() == 0)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		return jvo;
	}

	// Keep the original filename for the validation and upload steps.
	const std::string originalFileName =
		partfile->getFilename().getValue("");

	// Validate the manually parsed multipart request.
	const std::string errorMessage =
		FileUploadDTO::validateMultipart(file, folderTypeText);

	if (!errorMessage.empty())
	{
		jvo->init(
			nullptr,
			ResultStatus(errorMessage, RS_PARAMS_INVALID.getCode())
		);
		return jvo;
	}

	int folderType = 1;
	if (folderTypeText && !folderTypeText->empty())
	{
		folderType = std::atoi(folderTypeText.getValue("").c_str());
	}

	auto fileData = FileService().uploadFile(
		file,
		originalFileName,
		static_cast<std::uint32_t>(folderType),
		payload
	);
	if (!fileData)
	{
		jvo->fail({});
		return jvo;
	}

	jvo->success(fileData);
	return jvo;
}
