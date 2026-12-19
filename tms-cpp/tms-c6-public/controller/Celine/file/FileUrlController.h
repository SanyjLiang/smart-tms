#pragma once

/*
 FileUrlController: query the public url of a stored file by its file key
*/
#ifndef FILEURLCONTROLLER_H_
#define FILEURLCONTROLLER_H_


#include"ApiHelper.h"
#include"ServerInfo.h"
#include"domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tag")

class FileUrlController:public oatpp::web::server::api::ApiController{
        // Access entry of the controller
        API_ACCESS_DECLARE(FileUrlController);
    public:
        // Query the url by file key
        API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.query-by-key.summary"),queryFileUrl,StringJsonVO::Wrapper,API_TAG,
            API_DEF_ADD_QUERY_PARAMS(String,"fileKey",ZH_WORDS_GETTER("file.field.fileKey"),"group1/M00/00/00/test-dict.xlsx",true);
        );
        // Endpoint binding
        API_HANDLER_ENDPOINT_AUTH(API_M_GET,"/app/common/file/query-by-key",queryFileUrl,QUERY(String,fileKey),execQueryFileUrl(fileKey));

    private:
    StringJsonVO::Wrapper execQueryFileUrl(const String& fileKey);
};


#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif  //FILEURLCONTROLLER_H_
