package com.zeroone.star.j8.transitcost.controller;

import com.zeroone.star.project.components.fastdfs.FastDfsClientComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsFileInfo;
import com.zeroone.star.project.dto.FileDTO;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.context.annotation.Lazy;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestPart;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.multipart.MultipartFile;

/**
 * <p>
 * 描述：通用文件上传接口
 * </p>
 * <p>将前端选择的文件存入 FastDFS，返回可直接访问的地址，供各业务附件字段使用。</p>
 * <p>典型用法：先调用本接口拿到 FileDTO，再把返回对象放进业务入参的附件数组
 * （如核销凭证、费用凭证、提交核算附件、核算凭证），业务表只落库第一个文件的 url。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Tag(name = "通用上传", description = "文件上传（FastDFS），供各业务附件字段使用")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995"),
        @ApiResponse(responseCode = "9994", description = "上传失败（FastDFS 不可用等），HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
@RestController
@RequestMapping("/support/file")
public class FileController {

    /**
     * FastDFS 上传组件；依赖 Nacos third-services.yaml 中的 fastdfs 配置
     */
    @Lazy
    @Resource
    private FastDfsClientComponent fastDfsClientComponent;

    /**
     * 上传单个文件
     *
     * @param file 表单文件字段，字段名必须为 file
     * @return 文件信息（url / name / size）
     */
    @Operation(summary = "上传文件",
            description = "multipart/form-data 上传，表单字段名 file；返回 url 用于业务附件字段")
    @ApiResponse(responseCode = "200", description = "成功返回 FileDTO",
            content = @Content(mediaType = MediaType.APPLICATION_JSON_VALUE,
                    schema = @Schema(implementation = FileDTO.class)))
    @PostMapping(value = "/upload",
            consumes = MediaType.MULTIPART_FORM_DATA_VALUE,
            produces = MediaType.APPLICATION_JSON_VALUE)
    public JsonVO<FileDTO> upload(
            @Parameter(description = "待上传文件", required = true)
            @RequestPart("file") MultipartFile file) {
        if (file == null || file.isEmpty()) {
            throw new IllegalArgumentException("上传文件不能为空");
        }
        String originalName = file.getOriginalFilename();
        // 取扩展名（不含点），FastDFS 按扩展名分目录存储
        String extName = "";
        if (originalName != null) {
            int dot = originalName.lastIndexOf('.');
            if (dot >= 0 && dot < originalName.length() - 1) {
                extName = originalName.substring(dot + 1);
            }
        }
        try {
            FastDfsFileInfo info = fastDfsClientComponent.uploadFile(file.getBytes(), extName);
            if (info == null || info.getGroup() == null || info.getStorageId() == null) {
                throw new IllegalStateException("FastDFS 未返回文件路径");
            }
            FileDTO dto = new FileDTO();
            // FastDFS 路径格式：group + "/" + storageId，例如 group1/M00/00/00/xxx.pdf
            dto.setUrl(info.getGroup() + "/" + info.getStorageId());
            dto.setName(originalName);
            dto.setSize(file.getSize());
            return JsonVO.success(dto);
        } catch (Exception e) {
            throw new RuntimeException("文件上传失败：" + e.getMessage(), e);
        }
    }
}