package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileDeleteDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileMoveDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileRenameDTO;
import com.zeroone.star.project.j2.sm.fm.FileApis;
import com.zeroone.star.project.query.j2.sm.fm.FileQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.fm.FileUploadVO;
import com.zeroone.star.project.vo.j2.sm.fm.FileVO;
import com.zeroone.star.sysmanager.service.IFileService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.core.io.Resource;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.multipart.MultipartFile;

/**
 * <p>
 * 文件表 前端控制器
 * </p>
 *
 * @author fengxing
 * @since 2026-11-19
 */
@RestController
@RequestMapping("/file")
@Tag(name = "文件管理", description = "文件管理接口")
@Validated
public class FileController implements FileApis {
    @Autowired
    private IFileService fileService;

    @Operation(summary = "获取文件列表")
    @Override
    @GetMapping("query-list")
    public JsonVO<PageDTO<FileVO>> queryFileList(@Valid FileQuery query) {
        return JsonVO.success(
                fileService.queryFileList(query)
        );
    }

    @Operation(summary = "获取文件URL", description = "根据 fileKey 返回文件访问地址")
    @Override
    @GetMapping("query-url")
    public JsonVO<String> getFileUrl(@RequestParam("fileKey") String fileKey) {
        return JsonVO.success(fileService.getFileUrl(fileKey));
    }

    @Operation(summary = "下载文件")
    @Override
    @GetMapping("download")
    public ResponseEntity<Resource> downloadFile(@RequestParam("fileKey") String fileKey) {
        return fileService.downloadFile(fileKey);
    }

    @Operation(summary = "上传文件")
    @Override
    @PostMapping(value = "upload", consumes = MediaType.MULTIPART_FORM_DATA_VALUE)
    public JsonVO<FileUploadVO> uploadFile(@RequestPart(value = "file", required = true) MultipartFile file,
                                           @RequestParam("folderType")
                                           Integer folderType) {
        return JsonVO.success(fileService.uploadFile(file, folderType));
    }

    @Operation(summary = "重命名文件")
    @Override
    @PutMapping("rename")
    public JsonVO<Boolean> renameFile(@Valid @RequestBody FileRenameDTO dto) {
        return JsonVO.success(fileService.renameFile(dto));
    }

    @Operation(summary = "调整文件目录")
    @Override
    @PutMapping("move")
    public JsonVO<FileVO> moveFile(@Valid @RequestBody FileMoveDTO dto) {
        return JsonVO.success(fileService.moveFile(dto));
    }

    @Operation(summary = "删除文件")
    @Override
    @DeleteMapping("delete")
    public JsonVO<Integer> deleteFiles(@Valid @RequestBody FileDeleteDTO dto) {
        return JsonVO.success(fileService.deleteFiles(dto));
    }
}
