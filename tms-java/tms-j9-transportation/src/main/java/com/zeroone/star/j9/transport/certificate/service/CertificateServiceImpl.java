package com.zeroone.star.j9.transport.certificate.service;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.core.toolkit.Wrappers;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.fasterxml.jackson.core.JsonProcessingException;
import com.fasterxml.jackson.databind.ObjectMapper;
import com.zeroone.star.j9.transport.certificate.CertificateConverter;
import com.zeroone.star.j9.transport.certificate.CertificateMapper;
import com.zeroone.star.j9.transport.certificate.entity.ExpireReminderTimeDO;
import com.zeroone.star.j9.transport.certificate.entity.ExpiredCertificateDO;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.certificate.CertificateReminderSettingDTO;
import com.zeroone.star.project.dto.j9.certificate.CertificateReminderTimeDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.query.j9.certificate.CertificatePageQuery;
import com.zeroone.star.project.vo.j9.certificate.CertificateListVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateReminderSettingVO;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.time.LocalDateTime;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;

/**
 * 到期证件业务逻辑层实现。
 * 业务板块：运输业务 / 到期证件
 *
 * <p>三个接口对应的实现：</p>
 * <ol>
 *   <li>{@link #queryCertificatePage} —— 查 t_expired_certificate，带企业隔离 + 多条件筛选 + 分页</li>
 *   <li>{@link #queryReminderTime} —— 查 t_expire_reminder_time，把 config 里的 JSON 串解析成 typeList</li>
 *   <li>{@link #modifyReminderTime} —— 把 typeList 序列化成 JSON 串写回 config，有则改、无则增</li>
 * </ol>
 *
 * @author fengyishi
 */
@Slf4j
@Service
public class CertificateServiceImpl implements CertificateService {

    /**
     * config 字段是 varchar(2000)，这里限一下写入长度，
     * 超过说明前端传了异常数据（11 个类型正常序列化后约 350 字符）
     */
    private static final int CONFIG_MAX_LENGTH = 2000;

    /** JSON 序列化/反序列化工具，线程安全，可以做成常量复用 */
    private static final ObjectMapper OBJECT_MAPPER = new ObjectMapper();

    @Resource
    private CertificateMapper certificateMapper;

    @Resource
    private UserHolder userHolder;

    /**
     * 分页查询到期证件列表。
     *
     * @param query 查询条件
     * @return 分页结果
     */
    @Override
    public PageDTO<CertificateListVO> queryCertificatePage(CertificatePageQuery query) {
        // 1. 企业隔离：这个接口只允许看自己企业的数据
        Long enterpriseId = currentEnterpriseId();

        // 2. 组装查询条件
        LambdaQueryWrapper<ExpiredCertificateDO> wrapper = Wrappers.lambdaQuery();
        wrapper.eq(ExpiredCertificateDO::getEnterpriseId, enterpriseId);

        // 关键字：表里能搜的是「模块业务名称」和「备注」两列
        // （swagger 上写的「关联订单 / 所属公司」在本表没有对应列，不做假条件）
        String searchWord = query.getSearchWord();
        if (StringUtils.hasText(searchWord)) {
            String keyword = searchWord.trim();
            wrapper.and(w -> w.like(ExpiredCertificateDO::getModuleName, keyword)
                    .or()
                    .like(ExpiredCertificateDO::getRemark, keyword));
        }

        // 到期时间范围（闭区间）
        if (query.getStartDate() != null) {
            wrapper.ge(ExpiredCertificateDO::getExpiredTime, query.getStartDate());
        }
        if (query.getEndDate() != null) {
            wrapper.le(ExpiredCertificateDO::getExpiredTime, query.getEndDate());
        }

        // 所属模块 / 证件类型 / 到期状态，传了才加条件
        if (query.getModuleType() != null) {
            wrapper.eq(ExpiredCertificateDO::getModuleType, query.getModuleType());
        }
        if (query.getType() != null) {
            wrapper.eq(ExpiredCertificateDO::getType, query.getType());
        }
        if (query.getStatus() != null) {
            wrapper.eq(ExpiredCertificateDO::getStatus, query.getStatus());
        }

        // 排序：越快到期的排越前；同一天到期的按主键倒序（后录入的在前）
        wrapper.orderByAsc(ExpiredCertificateDO::getExpiredTime)
                .orderByDesc(ExpiredCertificateDO::getId);

        // 3. 分页查询（MyBatis-Plus 生成的 SQL 会明确列出实体所有列，不会有 SELECT *）
        Page<ExpiredCertificateDO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        Page<ExpiredCertificateDO> result = certificateMapper.selectPage(page, wrapper);

        // 4. DO → VO（用框架已有的 PageDTO.create 做分页转换，不重复造轮子）
        return PageDTO.<CertificateListVO, ExpiredCertificateDO>create(result, CertificateConverter::toListVO);
    }

    /**
     * 查询当前企业的到期提醒时间设置。
     *
     * @return 提醒设置，typeList 一定不为 null
     */
    @Override
    public CertificateReminderSettingVO queryReminderTime() {
        Long enterpriseId = currentEnterpriseId();
        ExpireReminderTimeDO record = certificateMapper.selectReminderTimeByEnterpriseId(enterpriseId);

        // 从没配置过（查不到记录，或记录里 config 是空的）→ 返回业务默认值
        if (record == null || !StringUtils.hasText(record.getConfig())) {
            log.debug("企业[{}]还没有到期提醒配置，返回默认配置", enterpriseId);
            return CertificateConverter.buildDefaultSetting();
        }

        // 库里存的是 {"typeList":[{"type":1,"days":3}, ...]} 这一串，直接反序列化成 VO
        try {
            CertificateReminderSettingVO setting = OBJECT_MAPPER.readValue(
                    record.getConfig(), CertificateReminderSettingVO.class);
            if (setting == null || setting.getTypeList() == null) {
                return CertificateConverter.buildDefaultSetting();
            }
            return setting;
        } catch (JsonProcessingException e) {
            // config 是历史脏数据时不抛异常打挂接口，降级返回默认值，同时把原始内容打进日志便于排查
            log.warn("企业[{}]的到期提醒配置不是合法JSON，已降级返回默认配置，原始内容：{}",
                    enterpriseId, record.getConfig(), e);
            return CertificateConverter.buildDefaultSetting();
        }
    }

    /**
     * 批量保存当前企业的到期提醒时间设置。
     *
     * @param setting 各证件类型的提醒天数设置
     * @return 保存成功返回 true
     */
    @Override
    public boolean modifyReminderTime(CertificateReminderSettingDTO setting) {
        Long enterpriseId = currentEnterpriseId();
        List<CertificateReminderTimeDTO> typeList = (setting == null) ? null : setting.getTypeList();
        if (typeList == null || typeList.isEmpty()) {
            // @NotEmpty 已经在 Controller 层拦过，这里只是兜底，正常走不到
            throw new BusinessException(ResultStatus.PARAMS_INVALID, "提醒设置不能为空");
        }

        // 1. 按证件类型去重：同一个 type 传了多条，以最后一条为准。
        //    用 LinkedHashMap 保序，存进去的 JSON 顺序和前端传的一致，便于人眼核对。
        Map<Integer, CertificateReminderTimeDTO> mergedByType = new LinkedHashMap<>();
        for (CertificateReminderTimeDTO item : typeList) {
            if (item == null || item.getType() == null) {
                continue;
            }
            mergedByType.put(item.getType(), item);
        }

        // 2. 转成 {typeList:[...]} 结构后序列化成 JSON 串
        String config;
        try {
            CertificateReminderSettingVO settingVO =
                    CertificateConverter.toSettingVO(new ArrayList<>(mergedByType.values()));
            config = OBJECT_MAPPER.writeValueAsString(settingVO);
        } catch (JsonProcessingException e) {
            // VO 结构很简单，正常情况序列化不会失败；走到这里说明是我们自己组装数据出了问题，
            // 属于服务端内部错误，不是用户参数问题，所以用 SERVER_ERROR（9994）。
            // 堆栈只记日志，对前端只给一句可读的通用提示，不暴露内部细节。
            log.error("企业[{}]的到期提醒设置序列化失败", enterpriseId, e);
            throw new BusinessException(ResultStatus.SERVER_ERROR, "到期提醒设置保存失败，请稍后重试");
        }
        if (config.length() > CONFIG_MAX_LENGTH) {
            throw new BusinessException(ResultStatus.PARAMS_INVALID,
                    "提醒设置内容超出长度上限（" + CONFIG_MAX_LENGTH + "）");
        }

        // 3. 有记录就更新，没有就新增（主键用雪花ID，与 DO 上的 IdType.ASSIGN_ID 保持一致）
        LocalDateTime now = LocalDateTime.now();
        ExpireReminderTimeDO exist = certificateMapper.selectReminderTimeByEnterpriseId(enterpriseId);
        if (exist == null) {
            ExpireReminderTimeDO record = new ExpireReminderTimeDO();
            record.setId(IdWorker.getId());
            record.setEnterpriseId(enterpriseId);
            record.setConfig(config);
            record.setCreateTime(now);
            record.setUpdateTime(now);
            return certificateMapper.insertReminderTime(record) > 0;
        }

        exist.setConfig(config);
        exist.setUpdateTime(now);
        return certificateMapper.updateReminderTimeConfig(exist) > 0;
    }

    /**
     * 取当前登录用户所属企业id。
     *
     * <p>两张表的查询和保存都必须带 enterpriseId，否则会看到/改到别的企业的数据。
     * 取不到说明请求没带有效身份（没登录或网关没透传 user / Authorization 头），
     * 这时直接拒绝，不做"没企业就当全部"这种危险的降级。</p>
     *
     * <p>按小组约定，未登录返回 {@link ResultStatus#UNAUTHORIZED}（401），
     * 由 {@code GlobalExceptionHandler} 统一包装，不再抛 JDK 自带的异常
     * （抛 {@code IllegalStateException} 会落到 Exception 兜底分支，错报成 9994 服务器错误）。</p>
     *
     * @return 当前登录企业id
     */
    private Long currentEnterpriseId() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            throw new BusinessException(ResultStatus.UNAUTHORIZED, "请先登录有效企业账号");
        }
        return user.getEnterpriseId();
    }
}
