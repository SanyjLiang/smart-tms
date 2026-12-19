package com.zeroone.star.syslog.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ol.OperatorLogQuery;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import com.zeroone.star.syslog.entity.OperatorLog;
import com.zeroone.star.syslog.mapper.OperatorLogMapper;
import com.zeroone.star.syslog.service.IOperatorLogService;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;
import org.springframework.web.context.request.RequestAttributes;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import java.time.LocalDateTime;
import java.util.Collections;

/**
 * <p>
 * 描述：操作日志服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@Service
public class OperatorLogServiceImpl extends ServiceImpl<OperatorLogMapper, OperatorLog> implements IOperatorLogService {

    private static final int MAX_IP_LENGTH = 100;
    private static final int MAX_USER_AGENT_LENGTH = 1000;

    @Resource
    private MsOperatorLogMapper msMapper;

    @Override
    public PageDTO<OperatorLogVO> listOperatorLogs(OperatorLogQuery query) {
        long pageIndex = (query != null && query.getPageIndex() >= 1) ? query.getPageIndex() : 1L;
        long pageSize = (query != null && query.getPageSize() >= 1) ? query.getPageSize() : 10L;
        Page<OperatorLog> page = new Page<>(pageIndex, pageSize);

        LambdaQueryWrapper<OperatorLog> wrapper = Wrappers.lambdaQuery(OperatorLog.class)
                // 列表按流程图仅返回关键字段，避免拉取 param/fail_reason/user_agent 等大文本列
                .select(
                        OperatorLog::getOperateLogId,
                        OperatorLog::getOperateUserId,
                        OperatorLog::getOperateUserName,
                        OperatorLog::getModule,
                        OperatorLog::getUrl,
                        OperatorLog::getSuccessFlag,
                        OperatorLog::getCreateTime
                );

        if (query != null) {
            String keyword = trimToNull(query.getKeyword());
            if (keyword != null) {
                wrapper.and(w -> w.like(OperatorLog::getModule, keyword)
                        .or().like(OperatorLog::getContent, keyword)
                        .or().like(OperatorLog::getUrl, keyword));
            }
            String operateUserName = trimToNull(query.getOperateUserName());
            if (operateUserName != null) {
                wrapper.like(OperatorLog::getOperateUserName, operateUserName);
            }
            if (query.getStartDate() != null) {
                wrapper.ge(OperatorLog::getCreateTime, query.getStartDate().atStartOfDay());
            }
            if (query.getEndDate() != null) {
                // 使用次日零点开区间上限，覆盖当天全部时间且避免毫秒进位问题
                wrapper.lt(OperatorLog::getCreateTime, query.getEndDate().plusDays(1).atStartOfDay());
            }
        }

        wrapper.orderByDesc(OperatorLog::getCreateTime)
                .orderByDesc(OperatorLog::getOperateLogId);

        Page<OperatorLog> resultPage = baseMapper.selectPage(page, wrapper);
        PageDTO<OperatorLogVO> pageDTO = PageDTO.create(resultPage, msMapper::entityToVO);
        if (pageDTO.getRows() == null) {
            pageDTO.setRows(Collections.emptyList());
        }
        return pageDTO;
    }

    @Override
    public OperatorLogDetailVO getOperatorLogDetail(Long operateLogId) {
        if (operateLogId == null || operateLogId <= 0) {
            return null;
        }
        OperatorLog entity = baseMapper.selectById(operateLogId);
        return entity == null ? null : msMapper.entityToDetailVO(entity);
    }

    @Override
    public Long saveOperatorLog(OperatorLogAddDTO addDTO) {
        if (addDTO == null) {
            return null;
        }
        OperatorLog entity = msMapper.addDtoToEntity(addDTO);
        LocalDateTime now = LocalDateTime.now();
        if (entity.getCreateTime() == null) {
            entity.setCreateTime(now);
        }
        if (entity.getUpdateTime() == null) {
            entity.setUpdateTime(now);
        }
        fillRequestEnv(entity);
        return baseMapper.insert(entity) > 0 ? entity.getOperateLogId() : null;
    }

    /**
     * 入参未提供请求环境信息时，从当前 HTTP 请求上下文兜底补充 IP 与 User-Agent
     * @param entity 待落库的操作日志实体
     */
    private void fillRequestEnv(OperatorLog entity) {
        if (StringUtils.hasText(entity.getIp()) && StringUtils.hasText(entity.getUserAgent())) {
            return;
        }
        RequestAttributes attributes = RequestContextHolder.getRequestAttributes();
        if (!(attributes instanceof ServletRequestAttributes servletAttributes)) {
            return;
        }
        HttpServletRequest request = servletAttributes.getRequest();
        if (!StringUtils.hasText(entity.getIp())) {
            entity.setIp(truncate(resolveIp(request), MAX_IP_LENGTH));
        }
        if (!StringUtils.hasText(entity.getUserAgent())) {
            entity.setUserAgent(truncate(request.getHeader("User-Agent"), MAX_USER_AGENT_LENGTH));
        }
    }

    private String resolveIp(HttpServletRequest request) {
        String forwarded = request.getHeader("X-Forwarded-For");
        if (StringUtils.hasText(forwarded) && !"unknown".equalsIgnoreCase(forwarded)) {
            return forwarded.split(",")[0].trim();
        }
        String realIp = request.getHeader("X-Real-IP");
        if (StringUtils.hasText(realIp) && !"unknown".equalsIgnoreCase(realIp)) {
            return realIp.trim();
        }
        return request.getRemoteAddr();
    }

    private String trimToNull(String value) {
        if (!StringUtils.hasText(value)) {
            return null;
        }
        return value.trim();
    }

    private String truncate(String value, int maxLength) {
        if (value == null || value.length() <= maxLength) {
            return value;
        }
        return value.substring(0, maxLength);
    }
}
