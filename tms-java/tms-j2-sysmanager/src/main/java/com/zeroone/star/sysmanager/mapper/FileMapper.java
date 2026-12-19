package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j2.sm.fm.FileQuery;
import com.zeroone.star.sysmanager.entity.File;
import org.apache.ibatis.annotations.Param;

/**
 * <p>
 * 文件表 Mapper 接口
 * </p>
 *
 * @author fengxing
 * @since 2026-11-19
 */
public interface FileMapper extends BaseMapper<File> {

    /**
     * 分页查询文件列表
     * @param page  分页参数
     * @param query 查询条件
     * @return 文件分页数据
     */
    Page<File> selectFilePage(Page<File> page, @Param("query") FileQuery query);

    /**
     * 根据文件存储标识查询文件
     * @param fileKey 文件存储标识
     * @return 文件记录，不存在返回 null
     */
    File selectByFileKey(@Param("fileKey") String fileKey);
}
