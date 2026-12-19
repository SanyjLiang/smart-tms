package com.zeroone.star.project.j5.shipper.CreateShipper;

import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestPart;
import org.springframework.web.multipart.MultipartFile;

import java.util.List;


public interface CreateNewShipper {
    /**
     * 新增货主（表单 + 可选文件，后端上传 FastDFS 并回填 URL）
     *
     * @param dtoJson           货主表单 JSON 字符串
     * @param consignorImageFile 营业执照图片（可选）
     * @param attachmentFiles    附件（可选，多个）
     * @return 新增结果
     */
    @Operation(summary = "新增货主", description = "接收「新建货主」页面的基础信息、附件信息与四个子表格")
    @ApiResponse(responseCode = "200", description = "新增成功")
    @PostMapping(value = "Shipper/addShipper", consumes = MediaType.MULTIPART_FORM_DATA_VALUE)
    JsonVO<Void> addShipper(
            @Parameter(description = "新增货主入参 JSON 字符串", required = true)
            @RequestPart("dto") String dtoJson,
            @Parameter(description = "营业执照图片")
            @RequestPart(value = "consignorImageFile", required = false) MultipartFile consignorImageFile,
            @Parameter(description = "附件，可多个")
            @RequestPart(value = "attachmentFiles", required = false) List<MultipartFile> attachmentFiles);
}
