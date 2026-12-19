package com.zeroone.star.syslog.service.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.convert.Convert;
import cn.hutool.core.util.StrUtil;
import cn.hutool.json.JSONObject;
import cn.hutool.json.JSONUtil;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerDTO;
import com.zeroone.star.project.dto.j2.syslog.DataTracerQueryDTO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerDetailVO;
import com.zeroone.star.project.vo.j2.syslog.DataTracerVO;
import com.zeroone.star.syslog.entity.DataTracer;
import com.zeroone.star.syslog.mapper.DataTracerMapper;
import com.zeroone.star.syslog.service.IDataTracerService;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletRequest;
import lombok.extern.slf4j.Slf4j;
import org.springframework.stereotype.Service;
import org.springframework.web.context.request.RequestAttributes;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import java.time.LocalDateTime;
import java.time.LocalTime;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.Map;

/**
 * <p>
 * 描述：单据操作日志服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author PlanA
 * @version 1.0.0
 */
@Slf4j
@Service
public class DataTracerServiceImpl extends ServiceImpl<DataTracerMapper, DataTracer> implements IDataTracerService {

    /**
     * 页码默认值
     */
    private static final long DEFAULT_PAGE_INDEX = 1L;

    /**
     * 每页条数默认值
     */
    private static final long DEFAULT_PAGE_SIZE = 10L;

    /**
     * 每页条数上限，防止前端传入过大值拖垮查询
     */
    private static final long MAX_PAGE_SIZE = 200L;

    @Resource
    UserHolder userHolder;

    @Override
    public PageDTO<DataTracerVO> listDataTracer(DataTracerQueryDTO queryDTO) {
        DataTracerQueryDTO query = queryDTO == null ? new DataTracerQueryDTO() : queryDTO;
        long pageIndex = query.getPageIndex() == null ? DEFAULT_PAGE_INDEX : Math.max(DEFAULT_PAGE_INDEX, query.getPageIndex());
        long pageSize = query.getPageSize() == null ? DEFAULT_PAGE_SIZE : Math.min(MAX_PAGE_SIZE, Math.max(1L, query.getPageSize()));

        LambdaQueryWrapper<DataTracer> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(query.getBusinessType() != null, DataTracer::getBusinessType, query.getBusinessType())
                .eq(StrUtil.isNotBlank(query.getBusinessId()), DataTracer::getBusinessId, query.getBusinessId())
                .eq(query.getOperateType() != null, DataTracer::getOperateType, query.getOperateType())
                .like(StrUtil.isNotBlank(query.getOperatorName()), DataTracer::getOperatorName, query.getOperatorName())
                .ge(query.getStartDate() != null, DataTracer::getCreateTime,
                        query.getStartDate() == null ? null : query.getStartDate().atStartOfDay())
                .le(query.getEndDate() != null, DataTracer::getCreateTime,
                        query.getEndDate() == null ? null : LocalDateTime.of(query.getEndDate(), LocalTime.of(23, 59, 59)))
                .orderByDesc(DataTracer::getDataTracerId);

        Page<DataTracer> page = page(new Page<>(pageIndex, pageSize), wrapper);
        PageDTO<DataTracerVO> result = PageDTO.create(page, DataTracerVO::new);
        // 无数据时统一返回空列表，避免前端拿到 null 还要判空
        if (result.getRows() == null) {
            result.setRows(new ArrayList<>());
        }
        return result;
    }

    @Override
    public DataTracerDetailVO getDataTracerDetail(Long dataTracerId) {
        if (dataTracerId == null) {
            return null;
        }
        DataTracer entity = getById(dataTracerId);
        if (entity == null) {
            return null;
        }
        DataTracerDetailVO vo = BeanUtil.copyProperties(entity, DataTracerDetailVO.class);
        fillExtraData(entity, vo);
        return vo;
    }

    @Override
    public void saveOperateRecord(DataTracerDTO dataTracerDTO) {
        if (dataTracerDTO == null) {
            return;
        }
        try {
            DataTracer entity = BeanUtil.copyProperties(dataTracerDTO, DataTracer.class);
            fillRequestInfo(entity);
            applyOperatorDefaults(entity);
            save(entity);
        } catch (Exception e) {
            // 日志写入失败不能影响主业务，这里只记录异常
            log.error("写入单据操作日志失败，businessType={}, businessId={}",
                    dataTracerDTO.getBusinessType(), dataTracerDTO.getBusinessId(), e);
        }
    }

    /**
     * 解析 extra_data，填充变更对象类型与变更前后数据
     * 约定结构：{"objectClass":"...","before":{...},"after":{...}}，解析失败时降级为只返回基础字段
     * @param entity 日志实体
     * @param vo     详情对象
     */
    private void fillExtraData(DataTracer entity, DataTracerDetailVO vo) {
        String extraData = entity.getExtraData();
        if (StrUtil.isBlank(extraData)) {
            return;
        }
        try {
            JSONObject json = JSONUtil.parseObj(extraData);
            vo.setObjectClass(json.getStr("objectClass"));
            vo.setBeforeData(toMap(json.get("before")));
            vo.setAfterData(toMap(json.get("after")));
        } catch (Exception e) {
            log.warn("解析 extra_data 失败，dataTracerId={}", entity.getDataTracerId(), e);
        }
    }

    /**
     * 把 JSON 对象节点转成 Map，非对象节点返回 null
     * @param value JSON 节点
     * @return 转换结果
     */
    private Map<String, Object> toMap(Object value) {
        if (value instanceof JSONObject jsonObject) {
            return new LinkedHashMap<>(jsonObject);
        }
        if (value instanceof Map<?, ?> map) {
            Map<String, Object> result = new LinkedHashMap<>();
            map.forEach((key, item) -> result.put(Convert.toStr(key), item));
            return result;
        }
        return null;
    }

    /**
     * 从当前请求中补充操作人、IP 与 User-Agent，入参已有的值优先
     * @param entity 待写入的日志实体
     */
    private void fillRequestInfo(DataTracer entity) {
        RequestAttributes attributes = RequestContextHolder.getRequestAttributes();
        if (!(attributes instanceof ServletRequestAttributes servletAttributes)) {
            return;
        }
        HttpServletRequest request = servletAttributes.getRequest();
        if (StrUtil.isBlank(entity.getIp())) {
            entity.setIp(resolveIp(request));
        }
        if (StrUtil.isBlank(entity.getUserAgent())) {
            entity.setUserAgent(request.getHeader("User-Agent"));
        }
        if (StrUtil.isBlank(entity.getOperatorName()) || entity.getOperatorId() == null) {
            UserDTO user = userHolder.getCurrentUser();
            if (user != null) {
                if (entity.getOperatorId() == null) {
                    entity.setOperatorId(Convert.toLong(user.getId(), null));
                }
                if (StrUtil.isBlank(entity.getOperatorName())) {
                    entity.setOperatorName(user.getUsername());
                }
            }
        }
    }

    /**
     * 补齐操作人信息：业务服务直接调用且没有登录上下文时，按系统操作记录，避免 NOT NULL 字段导致写入失败
     * @param entity 待写入的日志实体
     */
    private void applyOperatorDefaults(DataTracer entity) {
        if (entity.getOperatorId() == null) {
            entity.setOperatorId(0L);
        }
        if (StrUtil.isBlank(entity.getOperatorName())) {
            entity.setOperatorName("系统任务");
        }
        if (entity.getOperatorType() == null) {
            entity.setOperatorType(4);
        }
        if (StrUtil.isBlank(entity.getOperatorTypeDesc())) {
            entity.setOperatorTypeDesc("系统");
        }
    }

    /**
     * 获取请求来源 IP，网关转发时优先取 X-Forwarded-For 的第一个地址
     * @param request 当前请求
     * @return 来源 IP
     */
    private String resolveIp(HttpServletRequest request) {
        String forwarded = request.getHeader("X-Forwarded-For");
        if (StrUtil.isNotBlank(forwarded) && !"unknown".equalsIgnoreCase(forwarded)) {
            return forwarded.split(",")[0].trim();
        }
        String realIp = request.getHeader("X-Real-IP");
        if (StrUtil.isNotBlank(realIp) && !"unknown".equalsIgnoreCase(realIp)) {
            return realIp;
        }
        return request.getRemoteAddr();
    }
}
