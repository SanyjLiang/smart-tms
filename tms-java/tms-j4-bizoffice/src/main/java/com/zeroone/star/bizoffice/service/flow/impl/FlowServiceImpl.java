package com.zeroone.star.bizoffice.service.flow.impl;

import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.toolkit.StringUtils;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.flow.FlowInstanceDO;
import com.zeroone.star.bizoffice.mapper.flow.FlowMapper;
import com.zeroone.star.bizoffice.service.flow.IFlowService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j4.bizoffice.flow.FlowInstanceQuery;
import com.zeroone.star.project.vo.j4.bizoffice.flow.FlowInstanceVO;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.Collections;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：审批流接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
@Service
@RequiredArgsConstructor
public class FlowServiceImpl extends ServiceImpl<FlowMapper, FlowInstanceDO> implements IFlowService {

    private final UserHolder userHolder;

    /** 审批状态中文名（与 FlowInstanceVO 文档约定一致：1 待审核，2 审核中，3 通过，4 驳回，5 抄送，9 撤销） */
    private static final Map<Integer, String> AUDIT_STATUS_NAMES = Map.of(
            1, "待审核",
            2, "审核中",
            3, "通过",
            4, "驳回",
            5, "抄送",
            9, "撤销");

    /** 流程类型中文名（与 FlowInstanceVO 文档约定一致：1 运单调度审核，2 油卡充值审核，3 付款审核，4 收款审核） */
    private static final Map<Integer, String> FLOW_TYPE_NAMES = Map.of(
            1, "运单调度审核",
            2, "油卡充值审核",
            3, "付款审核",
            4, "收款审核");

    /** 统一的时间展示格式 */
    private static final DateTimeFormatter TIME_FORMATTER = DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss");

    /**
     * 根据查询条件分页查询审批流实例
     * @param flowInstanceQuery 审批流实例查询条件
     * @return 审批流实例分页结果
     */
    @Override
    public PageDTO<FlowInstanceVO> listFlowInstances(FlowInstanceQuery flowInstanceQuery) {
        // 1. 解析当前登录用户（转成员工ID，用于“待我处理/我收到的/我发起的”过滤）
        Long userId = resolveUserId();
        if (userId == null) {
            // 无法识别当前用户时，用户维度（queryType=1/2/3）的查询无法定位“我”，直接返回空页
            // 当然，正常情况下这是不可能发送的
            return emptyPage(flowInstanceQuery);
        }

        // 2. 构建分页对象
        Page<FlowInstanceDO> doPage = new Page<>(flowInstanceQuery.getPageIndex(), flowInstanceQuery.getPageSize());

        // 3. 构建查询条件并执行分页查询
        Page<FlowInstanceDO> resultPage = baseMapper.selectPage(doPage, buildWrapper(flowInstanceQuery, userId));

        // 4. 批量解析发起人姓名（避免 N+1 查询）
        Map<Long, String> initiatorNames = resolveInitiatorNames(resultPage.getRecords());

        // 5. DO -> VO 并组装分页结果
        return PageDTO.create(resultPage, d -> toVO(d, initiatorNames));
    }

    /**
     * 根据查询条件构建 QueryWrapper
     *
     * @param query  查询条件
     * @param userId 当前用户（员工）ID
     */
    private QueryWrapper<FlowInstanceDO> buildWrapper(FlowInstanceQuery query, Long userId) {
        QueryWrapper<FlowInstanceDO> wrapper = new QueryWrapper<>();

        // ===== 流程类型 =====
        if (query.getFlowType() != null) {
            wrapper.eq("flow_type", query.getFlowType());
        }

        // ===== 审核状态（0 表示全部，无需过滤） =====
        if (query.getAuditStatus() != null && query.getAuditStatus() != 0) {
            wrapper.eq("audit_status", query.getAuditStatus());
        }

        // ===== 查询类型 =====
        Integer queryType = query.getQueryType();
        if (queryType != null) {
            if (queryType == 1) {
                // 待我处理：当前处理人（逗号分隔的多人ID）中包含我
                wrapper.apply("FIND_IN_SET({0}, current_handlers)", userId);
            } else if (queryType == 2) {
                // 我收到的：抄送给我（审批状态=抄送，且当前处理人包含我）
                wrapper.eq("audit_status", 5)
                        .apply("FIND_IN_SET({0}, current_handlers)", userId);
            } else if (queryType == 3) {
                // 我发起的：发起人是我
                wrapper.eq("initiator_id", userId);
            }
        }

        // ===== 创建时间范围 =====
        if (query.getStartTime() != null) {
            wrapper.ge("create_time", query.getStartTime());
        }
        if (query.getEndTime() != null) {
            wrapper.le("create_time", query.getEndTime());
        }

        // ===== 关键字（申请备注/申请人/审核单号/客商名称/司机信息） =====
        String kw = query.getKeyWords();
        if (StringUtils.isNotBlank(kw)) {
            String keyword = kw.trim();
            String like = "%" + keyword + "%";
            wrapper.and(w -> {
                // 申请备注、审核单号
                w.like("remark", keyword)
                        // 审核单号
                        .or().like("business_code", keyword);
                // 申请人（initiator_id 对应的员工真实姓名在 t_employee 表中）
                w.or().apply("initiator_id IN (SELECT employee_id FROM t_employee WHERE actual_name LIKE {0})", like);
                // 客商名称、司机信息都存放在十个扩展字段中，对非空值做模糊匹配
                // 没办法，表是这样设计的，我感觉只能这样了
                for (int i = 1; i <= 10; i++) {
                    w.or().like("extend_field" + i, keyword);
                }
            });
        }

        // ===== 排序：创建时间倒序 =====
        wrapper.orderByDesc("create_time");
        return wrapper;
    }

    /**
     * 批量解析发起人姓名
     *
     * @param records 当前页的流程实例集合
     * @return 发起人ID -> 真实姓名的映射
     */
    private Map<Long, String> resolveInitiatorNames(List<FlowInstanceDO> records) {
        if (records == null || records.isEmpty()) {
            return Collections.emptyMap();
        }
        List<Long> ids = records.stream()
                .map(FlowInstanceDO::getInitiatorId)
                .filter(Objects::nonNull)
                .distinct()
                .collect(Collectors.toList());
        if (ids.isEmpty()) {
            return Collections.emptyMap();
        }
        Map<Long, String> nameMap = new LinkedHashMap<>();
        for (Map<String, Object> row : baseMapper.selectEmployeeNames(ids)) {
            Object idObj = row.get("employee_id");
            Object nameObj = row.get("actual_name");
            if (idObj != null && nameObj != null) {
                nameMap.put(Long.valueOf(idObj.toString()), nameObj.toString());
            }
        }
        return nameMap;
    }

    /**
     * 将流程实例 DO 转成列表 VO
     *
     * @param d               流程实例 DO
     * @param initiatorNames  发起人姓名映射
     */
    private FlowInstanceVO toVO(FlowInstanceDO d, Map<Long, String> initiatorNames) {
        FlowInstanceVO vo = new FlowInstanceVO();
        vo.setId(d.getInstanceId());
        vo.setFlowTypeName(FLOW_TYPE_NAMES.get(d.getFlowType()));
        vo.setBusinessCode(d.getBusinessCode());
        vo.setSummary(buildSummary(d));
        vo.setRemark(d.getRemark());
        // 发起人姓名优先取映射结果，取不到则回退为ID，避免前端空值
        vo.setInitiator(d.getInitiatorId() == null
                ? null
                : initiatorNames.getOrDefault(d.getInitiatorId(), String.valueOf(d.getInitiatorId())));
        //====
        vo.setAuditStatus(AUDIT_STATUS_NAMES.get(d.getAuditStatus()));
        vo.setCurrentHandlerName(d.getCurrentHandlerNames());
        vo.setCreateTime(formatTime(d.getCreateTime()));
        vo.setFinishTime(formatTime(d.getFinishTime()));
        return vo;
    }

    /**
     * 从十个扩展字段中取出“非空”字段，组装成摘要 Map（key=字段名，value=字段值）
     */
    private Map<String, String> buildSummary(FlowInstanceDO d) {
        Map<String, String> summary = new LinkedHashMap<>();
        putIfPresent(summary, d.getExtendFieldName1(), d.getExtendField1());
        putIfPresent(summary, d.getExtendFieldName2(), d.getExtendField2());
        putIfPresent(summary, d.getExtendFieldName3(), d.getExtendField3());
        putIfPresent(summary, d.getExtendFieldName4(), d.getExtendField4());
        putIfPresent(summary, d.getExtendFieldName5(), d.getExtendField5());
        putIfPresent(summary, d.getExtendFieldName6(), d.getExtendField6());
        putIfPresent(summary, d.getExtendFieldName7(), d.getExtendField7());
        putIfPresent(summary, d.getExtendFieldName8(), d.getExtendField8());
        putIfPresent(summary, d.getExtendFieldName9(), d.getExtendField9());
        putIfPresent(summary, d.getExtendFieldName10(), d.getExtendField10());
        return summary;
    }

    /**
     * 仅当字段名与字段值都非空时才写入摘要
     */
    private void putIfPresent(Map<String, String> summary, String name, String value) {
        if (StringUtils.isNotBlank(name) && StringUtils.isNotBlank(value)) {
            summary.put(name, value);
        }
    }

    /**
     * 时间格式化为 yyyy-MM-dd HH:mm:ss，空值返回 null
     */
    private String formatTime(LocalDateTime time) {
        return time == null ? null : time.format(TIME_FORMATTER);
    }

    /**
     * 解析当前登录用户ID，返回员工ID（Long）。解析失败返回 null。
     */
    private Long resolveUserId() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || StringUtils.isBlank(user.getId())) {
            return null;
        }
        try {
            return Long.valueOf(user.getId());
        } catch (NumberFormatException e) {
            return null;
        }
    }

    /**
     * 构建空分页结果（用于无法识别用户等场景）
     */
    private PageDTO<FlowInstanceVO> emptyPage(FlowInstanceQuery query) {
        PageDTO<FlowInstanceVO> dto = new PageDTO<>();
        dto.setPageIndex(query.getPageIndex());
        dto.setPageSize(query.getPageSize());
        dto.setTotal(0L);
        dto.setPages(0L);
        dto.setRows(Collections.emptyList());
        return dto;
    }
}
