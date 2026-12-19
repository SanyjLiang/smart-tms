package com.zeroone.star.sysmanager.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileDeleteDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileMoveDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileRenameDTO;
import com.zeroone.star.project.query.j2.sm.fm.FileQuery;
import com.zeroone.star.project.vo.j2.sm.fm.FileUploadVO;
import com.zeroone.star.project.vo.j2.sm.fm.FileVO;
import com.zeroone.star.sysmanager.entity.File;
import com.baomidou.mybatisplus.extension.service.IService;
import org.springframework.core.io.Resource;
import org.springframework.http.ResponseEntity;
import org.springframework.web.multipart.MultipartFile;

/**
 * <p>
 * 文件表 服务类
 * </p>
 *
 * @author fengxing
 * @since 2026-11-19
 */
public interface IFileService extends IService<File> {
    /**
     * 获取文件列表
     * @param query
     * @return
     */
    PageDTO<FileVO> queryFileList(FileQuery query);

    /**
     * 获取文件URL
     * @param fileKey
     * @return
     */
    String getFileUrl(String fileKey);

    /**
     * 下载文件
     * @param fileKey
     * @return
     */
    ResponseEntity<Resource> downloadFile(String fileKey);

    /**
     * 上传文件
     * @param file
     * @param folderType
     * @return
     */
    FileUploadVO uploadFile(MultipartFile file, Integer folderType);

    /**
     * 重命名文件
     * @param dto
     * @return
     */
    boolean renameFile(FileRenameDTO dto);

    /**
     * 移动文件,调整目录
     * @param dto
     * @return
     */
    FileVO moveFile(FileMoveDTO dto);

    /**
     * 删除文件
     * @param dto
     * @return
     */
    int deleteFiles(FileDeleteDTO dto);
}
