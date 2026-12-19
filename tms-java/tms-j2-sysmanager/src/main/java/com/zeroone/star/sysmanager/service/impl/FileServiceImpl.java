package com.zeroone.star.sysmanager.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.components.fastdfs.FastDfsClientComponent;
import com.zeroone.star.project.components.fastdfs.FastDfsFileInfo;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileDeleteDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileMoveDTO;
import com.zeroone.star.project.dto.j2.sm.fm.FileRenameDTO;
import com.zeroone.star.project.query.j2.sm.fm.FileQuery;
import com.zeroone.star.project.vo.j2.sm.fm.FileUploadVO;
import com.zeroone.star.project.vo.j2.sm.fm.FileVO;
import com.zeroone.star.sysmanager.constant.FileCacheConstant;
import com.zeroone.star.sysmanager.constant.FileFolderTypeEnum;
import com.zeroone.star.sysmanager.entity.File;
import com.zeroone.star.sysmanager.exception.BusinessException;
import com.zeroone.star.sysmanager.mapper.FileMapper;
import com.zeroone.star.sysmanager.service.IFileService;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;

import lombok.extern.slf4j.Slf4j;
import org.springframework.core.io.ByteArrayResource;
import org.springframework.core.io.Resource;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.http.ContentDisposition;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;
import org.springframework.web.multipart.MultipartFile;

import java.nio.charset.StandardCharsets;
import java.util.Collections;
import java.util.concurrent.TimeUnit;

/**
 * <p>
 * 文件表 服务实现类
 * </p>
 *
 * @author fengxing
 * @since 2026-11-19
 */
@Slf4j
@Service
public class FileServiceImpl extends ServiceImpl<FileMapper, File> implements IFileService {

    @Autowired
    private FastDfsClientComponent dfs;

    @Autowired
    private UserHolder userHolder;

    @Autowired
    private RedisTemplate<String, Object> redisTemplate;

    @Value("${fastdfs.nginx-servers}")
    private String downloadServer;
    /**
     * 获取文件列表
     * @param query 查询参数
     * @return
     */
    @Override
    public PageDTO<FileVO> queryFileList(FileQuery query) {
        // 先把FileQuery转为MybatisPlus的分页对象(Page)
        Page<File> page = new Page<>(query.getPageIndex(), query.getPageSize());
        // 调用MybatisPlus的分页查询方法
        Page<File> resultPage = baseMapper.selectFilePage(page, query);
        // File转换为FileVO 并组装分页信息
        PageDTO<FileVO> result = PageDTO.create(resultPage, this::convertToVO);
        // 空结果时 rows 为 null，给前端空数组
        if (result.getRows() == null) {
            result.setRows(Collections.emptyList());
        }
        return result;
    }

    /**
     * 转换File实体为FileVO
     * @param file
     * @return
     */
    private FileVO convertToVO(File file) {

        return BeanUtil.copyProperties(file, FileVO.class);
    }

    /**
     * 获取文件URL
     * @param fileKey 文件Key
     * @return 文件URL
     */
    @Override
    public String getFileUrl(String fileKey) {
        // 解析fileKey
        FastDfsFileInfo fileInfo = parseFileKey(fileKey);

        // 从缓存中获取文件URL
        String cacheKey = FileCacheConstant.FILE_URL_KEY + fileKey;
        // 先尝试读取缓存
        try {
            Object cacheValue = redisTemplate.opsForValue().get(cacheKey);
            if(cacheValue instanceof String cacheUrl && !cacheUrl.isBlank()) {
                return cacheUrl;
            }
        } catch (Exception e) {
            log.warn("从缓存中获取文件URL失败，fileKey={}", fileKey, e);
        }

        // 缓存未命中时，确认数据库记录仍然存在
        File fileEntity = baseMapper.selectByFileKey(fileKey);
        if (fileEntity == null) {
            throw new BusinessException("文件不存在");
        }

        // 确认文件仍存在后再生成并缓存 URL
        String fileUrl = dfs.fetchUrl(fileInfo, "http://" + downloadServer, false);
        if (fileUrl == null || fileUrl.isBlank()) {
            throw new IllegalStateException("文件URL生成失败");
        }

        try {
            redisTemplate.opsForValue().set(
                    cacheKey,
                    fileUrl,
                    FileCacheConstant.FILE_URL_TTL_MINUTES,
                    TimeUnit.MINUTES
            );
        } catch (Exception e) {
            log.warn("写入文件URL缓存失败，fileKey={}", fileKey, e);
        }
        // 返回文件URL
        return fileUrl;
    }

    /**
     * 下载文件
     * 流程：解析 fileKey -> 校验数据库记录 -> 从 FastDFS 读取内容 -> 包装成文件流响应
     * @param fileKey 文件存储标识（格式：group/storageId）
     * @return 200 响应，响应头为二进制类型，响应体为文件字节流
     */
    @Override
    public ResponseEntity<Resource> downloadFile(String fileKey) {
        // 1. 校验并解析 fileKey，得到 FastDFS 定位信息（group + storageId）
        FastDfsFileInfo fileInfo = parseFileKey(fileKey);

        // 2. 校验文件记录：fileKey 必须存在于 t_file，避免下载数据库中不存在的文件
        String metaCacheKey = FileCacheConstant.FILE_META_KEY + fileKey;

        File fileEntity = null;

        // 从缓存中获取文件元数据
        // *****************
        try {
            Object cacheValue = redisTemplate.opsForValue().get(metaCacheKey);

            if (cacheValue instanceof File cachedFile) {
                fileEntity = cachedFile;
            }
        } catch (Exception e) {
            log.warn("读取文件元数据缓存失败，fileKey={}", fileKey, e);
        }

        if (fileEntity == null) {
            fileEntity = baseMapper.selectByFileKey(fileKey);

            if (fileEntity == null) {
                throw new BusinessException("文件不存在");
            }

            // 缓存文件元数据
            try {
                redisTemplate.opsForValue().set(
                        metaCacheKey,
                        fileEntity,
                        FileCacheConstant.FILE_META_TTL_MINUTES,
                        TimeUnit.MINUTES
                );
            } catch (Exception e) {
                log.warn("写入文件元数据缓存失败，fileKey={}", fileKey, e);
            }
        }

        try {
            // 3. 从 FastDFS 读取文件字节，文件不存在或读取失败会抛出异常
            byte[] fileBytes = dfs.downloadFile(fileInfo);
            // 空内容视为异常，避免返回 0 字节的“成功”响应
            if (fileBytes == null || fileBytes.length == 0) {
                throw new IllegalStateException("文件内容为空");
            }

            // 4. 包装为 Spring 的 Resource，由消息转换器负责写出文件流
            Resource resource = new ByteArrayResource(fileBytes);

            // 5. 设置响应头：二进制流类型 + 内容长度（浏览器据此显示下载进度）
            HttpHeaders headers = new HttpHeaders();
            headers.setContentType(MediaType.APPLICATION_OCTET_STREAM);
            headers.setContentLength(fileBytes.length);
            // 以附件形式下载，文件名取库里的原始文件名，UTF-8 避免中文乱码
            headers.setContentDisposition(
                    ContentDisposition.attachment()
                            .filename(fileEntity.getFileName(), StandardCharsets.UTF_8)
                            .build()
            );

            // 6. 返回 200，响应体是文件内容（Controller 直接返回，不再包 JsonVO）
            return ResponseEntity
                    .ok()
                    .headers(headers)
                    .body(resource);
        } catch (Exception e) {
            // FastDFS 读取等技术异常统一转为业务异常，由全局异常处理器返回错误提示
            throw new IllegalStateException("文件下载失败", e);
        }
    }

    /**
     * 解析文件Key为FastDfsFileinfo对象
     * @param fileKey
     * @return
     */
    private FastDfsFileInfo parseFileKey(String fileKey) {
        // 先校验fileKey
        if (fileKey == null || fileKey.isBlank()) {
            throw new BusinessException("文件Key不能为空");
        }
        // 拆分 group 和 storageId：group 是第一个 / 之前，storageId 是其后全部内容
        int groupIndex = fileKey.indexOf("/");
        if (groupIndex <= 0 || groupIndex == fileKey.length() - 1) {
            throw new BusinessException("文件Key格式错误");
        }
        String group = fileKey.substring(0, groupIndex);
        String storageId = fileKey.substring(groupIndex + 1);
        // 构造FastDfsFileinfo对象
        return FastDfsFileInfo.builder()
                .group(group)
                .storageId(storageId)
                .build();
       }

    /**
     * 上传文件
     * 流程：校验文件 -> 校验分类 -> 校验用户 -> 上传文件 -> 保存数据库记录
     * @param file
     * @param folderType
     * @return
     */
    @Override
    public FileUploadVO uploadFile(MultipartFile file, Integer folderType) {
        // 校验文件是否为空
        if (file == null || file.isEmpty()) {
            throw new BusinessException("文件不能为空");
        }
        // 校验文件名和扩展名
        String originalFilename = file.getOriginalFilename();
        if (originalFilename == null || originalFilename.isBlank()) {
            throw new BusinessException("文件名不能为空");
        }
        // 校验文件扩展名是否合法
        int dotIndex = originalFilename.lastIndexOf(".");
        if (dotIndex <= 0 || dotIndex == originalFilename.length() - 1) {
            throw new BusinessException("文件扩展名不合法");
        }
        // 校验文件名是否超过100个字符
        if (originalFilename.length() > 100) {
            throw new BusinessException("文件名称不能超过100个字符");
        }
        // 校验文件大小是否超过10MB
        if (file.getSize() > 10L * 1024 * 1024) {
            throw new BusinessException("文件大小不能超过10MB");
        }
        // 校验分类名是否正确
        FileFolderTypeEnum folderTypeEnum = FileFolderTypeEnum.getByValue(folderType);
        if (folderTypeEnum == null) {
            throw new BusinessException("文件分类错误");
        }

        // 先校验用户并拿到上传人编号，避免文件已上传到 FastDFS 后才发现未登录，还要额外删除补偿
        // 获取用户
        UserDTO currentUser = userHolder.getCurrentUser();
        // 校验用户是否登录
        if (currentUser == null) {
            throw new BusinessException("用户未登录");
        }

        String userId = currentUser.getId();
        // 校验用户编号是否为空
        if (userId == null || userId.isBlank()) {
            throw new BusinessException("当前用户信息无效");
        }
        Long creatorId = null;
        try {
            creatorId = Long.parseLong(userId.trim());
        } catch (NumberFormatException e) {
            throw new BusinessException("当前用户信息无效", e);
        }

        FastDfsFileInfo fileInfo = null;
        // 进行文件上传
        try {
            // 获取文件后缀名
            String fileExt = originalFilename.substring(dotIndex + 1);
            // 上传文件到FastDFS
            // fileInfo中group（文件在FastDFS中的分组名称）、storageId（文件在FastDFS中的存储节点ID）、fileName（文件名）
            fileInfo = dfs.uploadFile(file.getBytes(), fileExt);
            // 校验文件上传是否成功
            if (fileInfo == null
                    || fileInfo.getGroup() == null
                    || fileInfo.getStorageId() == null) {
                throw new IllegalStateException("文件上传失败");
            }
            // 文件的fileKey
            String fileKey = fileInfo.getGroup() + "/" + fileInfo.getStorageId();
            // 文件下载地址URL
            String fileUrl = dfs.fetchUrl(fileInfo, "http://" + downloadServer, false);

            // 组装File实体
            File fileEntity = new File();
            fileEntity.setFolderType(folderTypeEnum.getValue());
            fileEntity.setFileName(file.getOriginalFilename());
            fileEntity.setFileSize(Math.toIntExact(file.getSize()));
            fileEntity.setFileKey(fileKey);
            fileEntity.setFileType(fileExt.toUpperCase());
            fileEntity.setCreatorId(creatorId);
            fileEntity.setCreatorName(currentUser.getUsername());
            // 保存文件
            if (!save(fileEntity)) {
                throw new IllegalStateException("文件信息保存失败");
            }
            // 转换为FileUploadVO
            FileUploadVO result =
                    BeanUtil.copyProperties(fileEntity, FileUploadVO.class);

            result.setFileUrl(fileUrl);
            // 缓存文件元数据
            // *****************
            String metaCacheKey = FileCacheConstant.FILE_META_KEY + fileKey;

            String urlCacheKey = FileCacheConstant.FILE_URL_KEY + fileKey;

            try {
                redisTemplate.opsForValue().set(
                        metaCacheKey,
                        fileEntity,
                        FileCacheConstant.FILE_META_TTL_MINUTES,
                        TimeUnit.MINUTES
                );

                if (fileUrl != null && !fileUrl.isBlank()) {
                    redisTemplate.opsForValue().set(
                            urlCacheKey,
                            fileUrl,
                            FileCacheConstant.FILE_URL_TTL_MINUTES,
                            TimeUnit.MINUTES
                    );
                }
            } catch (Exception e) {
                log.warn("上传文件后写入缓存失败，fileKey={}", fileKey, e);
            }
            return result;
        } catch (Exception e) {
            if (fileInfo != null) {
                try {
                    dfs.deleteFile(fileInfo);
                } catch (Exception ignored) {
                }
            }
            throw new IllegalStateException("文件上传失败", e);
        }

    }

    // *****************
    // 删除文件元数据缓存
    private void evictFileMetaCache(String fileKey) {
        try {
            redisTemplate.delete(
                    FileCacheConstant.FILE_META_KEY + fileKey
            );
        } catch (Exception e) {
            log.warn("删除文件元数据缓存失败，fileKey={}", fileKey, e);
        }
    }

    private void evictFileUrlCache(String fileKey) {
        try {
            redisTemplate.delete(
                    FileCacheConstant.FILE_URL_KEY + fileKey
            );
        } catch (Exception e) {
            log.warn("删除文件URL缓存失败，fileKey={}", fileKey, e);
        }
    }

    private void evictFileCache(String fileKey) {
        evictFileMetaCache(fileKey);
        evictFileUrlCache(fileKey);
    }

    /**
     * 重命名文件
     * 流程：校验文件是否存在 -> 更新文件名 -> 保存更新后的文件
     * @param dto
     * @return
     */
    @Override
    public boolean renameFile(FileRenameDTO dto) {
        // 先根据文件编号查询文件
        File file = getById(dto.getFileId());
        if (file == null) {
            // 文件不存在属于可提示的业务失败，由 BusinessExceptionHandler 转成 JsonVO.fail
            throw new BusinessException("文件不存在");
        }
        // 更新文件名
        // 非空字段都会被更新，查询后、更新前被更改，更新字段会被旧值覆盖
        // file.setFileName(dto.getNewFileName());
        File updateFile = new File();
        updateFile.setFileId(dto.getFileId());
        updateFile.setFileName(dto.getNewFileName());
        // 保存更新后的文件,updateById方法会只更新对应字段
        // return updateById(updateFile);
        // ***************
        if (!updateById(updateFile)) {
            throw new BusinessException("重命名文件失败");
        }

        evictFileMetaCache(file.getFileKey());
        return true;
    }

    /**
     * 调整文件目录
     * 流程：校验文件是否存在 -> 更新文件分类 -> 保存更新后的文件
     * @param dto
     * @return
     */
    @Override
    public FileVO moveFile(FileMoveDTO dto) {
        // 先获取文件
        File file = getById(dto.getFileId());
        if (file == null) {
            // 文件不存在属于可提示的业务失败，由 BusinessExceptionHandler 转成 JsonVO.fail
            throw new BusinessException("文件不存在");
        }
        // 获取目标分类并校验目标文件分类是否存在
        FileFolderTypeEnum folderTypeEnum =
                FileFolderTypeEnum.getByValue(dto.getTargetFolderType());
        if (folderTypeEnum == null) {
            throw new BusinessException("目标文件分类错误");
        }
        // 更新文件分类
        File updateFile = new File();
        updateFile.setFileId(dto.getFileId());
        updateFile.setFolderType(folderTypeEnum.getValue());
        // 保存更新后的文件信息
        if (!updateById(updateFile)) {
            throw new BusinessException("调整文件目录失败");
        }
        // ***************
        evictFileMetaCache(file.getFileKey());
        // 更新获取到的文件分类
        file.setFolderType(folderTypeEnum.getValue());
        // 转换为FileVO
        FileVO result = new FileVO();
        BeanUtil.copyProperties(file, result);
        return result;
    }

    /**
     * 删除文件
     * 流程：校验文件是否存在 ->删除文件在FastDFS中的存储 -> 删除文件信息
     * @param dto
     * @return
     */
    @Override
    public int deleteFiles(FileDeleteDTO dto) {
        File file = getById(dto.getFileId());
        if (file == null) {
            // 文件不存在属于可提示的业务失败，由 BusinessExceptionHandler 转成 JsonVO.fail
            throw new BusinessException("文件不存在");
        }
        FastDfsFileInfo fileInfo = parseFileKey(file.getFileKey());

        try {
            // 删除 FastDFS 物理文件属于技术操作，失败仍抛 IllegalStateException（服务器错误）
            int deleteResult = dfs.deleteFile(fileInfo);
            if (deleteResult != 0) {
                throw new IllegalStateException("文件删除失败,状态码:" + deleteResult);
            }
        } catch (Exception e) {
            throw new IllegalStateException("文件删除失败", e);
        }
        if (!removeById(dto.getFileId())) {
            // 记录已被并发删除，属于业务失败而非技术故障
            throw new BusinessException("文件不存在或已经被删除");
        }
        // ***************
        evictFileCache(file.getFileKey());
        return 1;
    }
}
