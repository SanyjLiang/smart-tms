package com.zeroone.star.syslog.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogAddDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogModifyDTO;
import com.zeroone.star.project.query.j2.sl.cl.ChangeLogQuery;
import com.zeroone.star.project.vo.j2.sl.cl.ChangeLogVO;
import com.zeroone.star.syslog.entity.ChangeLog;
import com.zeroone.star.syslog.mapper.ChangeLogMapper;
import com.zeroone.star.syslog.service.IChangeLogService;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

/**
 * <p>
 * 更新日志服务实现
 * </p>
 *
 * @author 你的名字
 * @since 2026-11-21
 */
@Service
public class ChangeLogServiceImpl extends ServiceImpl<ChangeLogMapper, ChangeLog> implements IChangeLogService {

    @Resource
    MsChangeLogMapper msMapper;

    @Override
    public PageDTO<ChangeLogVO> listAll(ChangeLogQuery query) {
        Page<ChangeLog> page = new Page<>(query.getPageIndex(), query.getPageSize());

        LambdaQueryWrapper<ChangeLog> wrapper = Wrappers.lambdaQuery(ChangeLog.class)
                .like(StringUtils.hasText(query.getVersion()), ChangeLog::getVersion, query.getVersion())
                .eq(query.getType() != null, ChangeLog::getType, query.getType())
                .like(StringUtils.hasText(query.getPublishAuthor()), ChangeLog::getPublishAuthor, query.getPublishAuthor())
                .ge(query.getStartDate() != null, ChangeLog::getPublicDate, query.getStartDate())
                .le(query.getEndDate() != null, ChangeLog::getPublicDate, query.getEndDate())
                .orderByDesc(ChangeLog::getPublicDate)
                .orderByDesc(ChangeLog::getChangeLogId);

        Page<ChangeLog> result = baseMapper.selectPage(page, wrapper);
        return PageDTO.create(result, msMapper::changeLogToVO);
    }

    @Override
    public ChangeLogVO getDetail(Long changeLogId) {
        ChangeLog entity = getById(changeLogId);
        return entity == null ? null : msMapper.changeLogToVO(entity);
    }

    @Override
    public boolean addChangeLog(ChangeLogAddDTO dto) {
        return save(msMapper.addDtoToEntity(dto));
    }

    @Override
    public boolean modifyChangeLog(ChangeLogModifyDTO dto) {
        return updateById(msMapper.modifyDtoToEntity(dto));
    }
}
