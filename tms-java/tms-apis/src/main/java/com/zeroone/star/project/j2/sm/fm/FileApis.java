package com.zeroone.star.project.j2.sm.fm;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileDeleteDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileMoveDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileRenameDTO;
import com.zeroone.star.project.query.j2.sm.fm.FileQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.fm.FileUploadVO;
import com.zeroone.star.project.vo.j2.sm.fm.FileVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;
import org.springframework.core.io.Resource;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.multipart.MultipartFile;

/**
 * 文件管理接口
 */
@Tag(name = "文件管理")
public interface FileApis {
    /**
     * 获取文件列表
     * @param query 文件列表查询条件
     * @return 分页文件列表
     */
    @Operation(summary = "获取文件列表")
    JsonVO<PageDTO<FileVO>> queryFileList(@Valid FileQuery query);

    /**
     * 获取文件访问地址
     * @param fileKey 文件Key
     * @return 文件访问URL
     */
    @Operation(summary = "获取文件URL",description = "根据 fileKey 返回文件访问地址")
    JsonVO<String> getFileUrl(@Parameter(description = "文件Key", example = "pu/common/xxx") String fileKey);

    /**
     * 下载文件
     * @param fileKey 文件Key
     * @return 文件流响应
     */
    @Operation(summary = "下载文件")
    ResponseEntity<Resource> downloadFile(@Parameter(description = "文件Key", example = "pu/common/xxx") String fileKey);

    /**
     * 上传文件
     * @param file 上传的文件
     * @param folderType 文件分类
     * @return 上传结果
     */
    @Operation(summary = "上传文件")
    JsonVO<FileUploadVO> uploadFile(
            @Parameter(description = "上传文件", required = true) MultipartFile file,

            @NotNull(message = "文件分类不能为空")
            @Min(value = 1, message = "文件分类必须大于0")
            @Parameter(description = "文件分类", example = "3", required = true)
            Integer folderType);


    /**
     * 重命名文件
     * @param dto 重命名请求参数
     * @return 重命名结果
     */
    @Operation(summary = "重命名文件")
    JsonVO<Boolean> renameFile(@Valid FileRenameDTO dto);

    /**
     * 调整文件目录
     * @param dto 文件移动请求参数
     * @return 移动后的文件信息
     */
    @Operation(summary = "调整文件目录")
    JsonVO<FileVO> moveFile(@Valid FileMoveDTO dto);

    /**
     * 删除文件
     * @param dto 文件删除请求参数
     * @return 删除的文件数量
     */
    @Operation(summary = "删除文件")
    JsonVO<Integer> deleteFiles(@Valid FileDeleteDTO dto);

}
