package com.zeroone.star.syslog.service.impl;

import com.alibaba.nacos.common.utils.StringUtils;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ll.LoginLogAddDTO;
import com.zeroone.star.project.query.j2.sl.ll.LoginLogQuery;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogKeyDataVo;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogVo;
import com.zeroone.star.syslog.entity.LoginLog;
import com.zeroone.star.syslog.mapper.LoginLogMapper;
import com.zeroone.star.syslog.service.ILoginLogService;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.util.UUID;
import java.util.stream.Collectors;

/**
 * <p>
 * 用户登录日志 服务实现类
 * </p>
 *
 * @author shouwang
 * @since 2026-11-23
 */
@Service
public class LoginLogServiceImpl extends ServiceImpl<LoginLogMapper, LoginLog> implements ILoginLogService {

    /** 单页最大条数，防止恶意大分页 */
    private static final long MAX_PAGE_SIZE = 500L;

    /** 登录异常标识默认值：0-正常（该列为 NOT NULL 且无默认值，必须显式赋值） */
    private static final int DEFAULT_LOGIN_EXCEPTION_FLAG = 0;

    @Resource
    private MsLoginLogMapper msLoginLogMapper;

    @Override
    public PageDTO<LoginLogKeyDataVo> LoginLogListAll(LoginLogQuery query, Long enterpriseId) {
        long pageIndex = Math.max(query.getPageIndex(), 1L);
        long pageSize = Math.min(Math.max(query.getPageSize(), 1L), MAX_PAGE_SIZE);

        // 企业ID为空时直接返回空页，绝不允许退化成全表查询
        if (enterpriseId == null) {
            return PageDTO.create(new Page<>(pageIndex, pageSize, 0L));
        }

        String keywords = StringUtils.hasText(query.getKeyWords()) ? query.getKeyWords().trim() : null;
        boolean hasKeywords = keywords != null;

        // 登录时间范围：beginTime 00:00:00 <= create_time < endTime+1天 00:00:00（包含结束日当天）
        LocalDateTime beginTime = query.getBeginTime() == null ? null : query.getBeginTime().atStartOfDay();
        LocalDateTime endExclusive = query.getEndTime() == null ? null : query.getEndTime().plusDays(1).atStartOfDay();

        // 关键字仅匹配前端提示的三列：用户名 / 登录IP / 备注
        LambdaQueryWrapper<LoginLog> wrapper = Wrappers.<LoginLog>lambdaQuery()
                // ===== 字段裁剪：列表只查这 8 列，不查 user_agent(text)/unique_code/remark/enterprise_id =====
                .select(LoginLog::getLoginLogId,
                        LoginLog::getUserId,
                        LoginLog::getUserName,
                        LoginLog::getUserType,
                        LoginLog::getLoginIp,
                        LoginLog::getLoginIpRegion,
                        LoginLog::getLoginResult,
                        LoginLog::getCreateTime)
                .eq(LoginLog::getEnterpriseId, enterpriseId)
                .eq(query.getLoginResult() != null, LoginLog::getLoginResult, query.getLoginResult())
                .ge(beginTime != null, LoginLog::getCreateTime, beginTime)
                .lt(endExclusive != null, LoginLog::getCreateTime, endExclusive)
                .and(hasKeywords, w -> w
                        .like(LoginLog::getUserName, keywords)
                        .or().like(LoginLog::getLoginIp, keywords)
                        .or().like(LoginLog::getRemark, keywords))
                .orderByDesc(LoginLog::getCreateTime)
                .orderByDesc(LoginLog::getLoginLogId);

        Page<LoginLog> entityPage = baseMapper.selectPage(new Page<>(pageIndex, pageSize), wrapper);

        // 手工转换：不使用 PageDTO.create(page, callback)，避免异常被静默吞掉、空结果时 rows 为 null
        Page<LoginLogKeyDataVo> voPage =
                new Page<>(entityPage.getCurrent(), entityPage.getSize(), entityPage.getTotal());
        voPage.setRecords(entityPage.getRecords().stream()
                .map(msLoginLogMapper::loginLogToLoginLogKeyDataVo)
                .collect(Collectors.toList()));
        return PageDTO.create(voPage);
    }

    @Override
    public LoginLogVo getLoginLogDetail(Long id, Long enterpriseId) {
        if (id == null || enterpriseId == null) {
            return null;
        }
        // 按 ID + 企业维度查询，防止横向越权读取其他企业的日志
        LoginLog loginLog = baseMapper.selectOne(Wrappers.<LoginLog>lambdaQuery()
                .eq(LoginLog::getLoginLogId, id)
                .eq(LoginLog::getEnterpriseId, enterpriseId));
        return loginLog == null ? null : msLoginLogMapper.loginLogToLoginLogVo(loginLog);
    }

    @Override
    public boolean addLoginLog(LoginLogAddDTO addDTO) {
        if (addDTO == null) {
            return false;
        }
        LoginLog loginLog = msLoginLogMapper.loginLogAddDTOToLoginLog(addDTO);
        if (loginLog == null) {
            return false;
        }
        // 登录唯一码：未传则由服务端生成（varchar(100)，去掉横杠后 32 位）
        if (!StringUtils.hasText(loginLog.getUniqueCode())) {
            loginLog.setUniqueCode(UUID.randomUUID().toString().replace("-", ""));
        }
        // 登录异常标识：tinyint NOT NULL 且无默认值，未传时必须补 0
        if (loginLog.getLoginExceptionFlag() == null) {
            loginLog.setLoginExceptionFlag((byte) DEFAULT_LOGIN_EXCEPTION_FLAG);
        }
        return save(loginLog);
    }
}
