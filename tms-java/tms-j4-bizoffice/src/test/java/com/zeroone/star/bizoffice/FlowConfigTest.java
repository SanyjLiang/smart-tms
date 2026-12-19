package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowConfigService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowConfigDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.FlowTaskDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.flowconfig.TaskConfigDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowListVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：流程配置（列表、覆盖式修改、节点参数校验）服务测试
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class FlowConfigTest extends AbstractBizofficeTest {

    @Resource
    IFlowConfigService flowConfigService;

    @Test
    @Transactional
    void testQueryFlowList() {
        long flowId = BASE_ID + 20;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 20, "运单调度审核", "{}");

        List<FlowListVO> list = flowConfigService.queryFlowList();
        System.out.println(JSONUtil.toJsonPrettyStr(list));
        assertNotNull(list);
        assertTrue(list.stream().anyMatch(vo -> vo.getFlowId().equals(flowId)), "列表中应包含新建的流程");

        //列表按流程类型升序返回，flow_type 有唯一约束，顺序必须严格递增
        List<Integer> flowTypes = list.stream().map(FlowListVO::getFlowType).toList();
        for (int i = 1; i < flowTypes.size(); i++) {
            assertTrue(flowTypes.get(i - 1) < flowTypes.get(i), "流程类型应按升序返回：" + flowTypes);
        }
    }

    @Test
    @Transactional
    void testModifyFlowConfig() {
        insertEmployee(BASE_ID + 21, "flow_admin");
        loginAs("flow_admin");

        long flowId = BASE_ID + 22;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 22, "改前流程名", "{}");
        // 旧节点，验证「先删后插」
        jdbc.update("""
                INSERT INTO t_flow_task (task_id, flow_id, enterprise_id, task_name, task_type, task_config, parent_ids)
                VALUES (?, ?, ?, ?, ?, ?, ?)
                """, BASE_ID + 23, flowId, ENTERPRISE_ID, "旧节点", 2, "{}", "0");

        FlowConfigDTO dto = new FlowConfigDTO();
        dto.setFlowId(flowId);
        dto.setFlowName("改后流程名");
        dto.setFlowType(22);

        TaskConfigDTO config = new TaskConfigDTO();
        config.setHandlerType(2);
        config.setConfigIdList(List.of(13L));

        FlowTaskDTO task = new FlowTaskDTO();
        task.setTaskName("审批节点");
        task.setTaskType(2);
        task.setTaskConfig(config);
        task.setParentId("0");
        dto.setTaskList(List.of(task));

        flowConfigService.modifyFlowConfig(dto);

        String flowName = jdbc.queryForObject("SELECT flow_name FROM t_flow WHERE flow_id = ?", String.class, flowId);
        Integer taskCount = jdbc.queryForObject("SELECT COUNT(*) FROM t_flow_task WHERE flow_id = ?", Integer.class, flowId);
        String taskConfig = jdbc.queryForObject(
                "SELECT task_config FROM t_flow_task WHERE flow_id = ?", String.class, flowId);
        System.out.println("主表名称 = " + flowName + "，节点数 = " + taskCount + "，节点配置 = " + taskConfig);

        assertEquals("改后流程名", flowName);
        assertEquals(1, taskCount, "旧节点应被删除且只保留新节点");
        assertTrue(JSONUtil.isTypeJSONObject(taskConfig), "节点配置应序列化为 JSON 字符串");
    }

    @Test
    @Transactional
    void testModifyFlowConfigKeepsOtherEnterpriseNodes() {
        insertEmployee(BASE_ID + 50, ENTERPRISE_ID, "flow_owner_a");
        insertEmployee(BASE_ID + 51, ENTERPRISE_ID + 1, "flow_owner_b");

        long flowId = BASE_ID + 52;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 52, "改前流程名", "{}");
        // 两家企业在同一流程下各自配了一个节点
        insertFlowTask(BASE_ID + 53, flowId, ENTERPRISE_ID, "A企业旧节点");
        insertFlowTask(BASE_ID + 54, flowId, ENTERPRISE_ID + 1, "B企业节点");

        // A 企业保存，把自己的节点换成新节点
        loginAs("flow_owner_a");
        TaskConfigDTO config = new TaskConfigDTO();
        config.setHandlerType(2);
        config.setConfigIdList(List.of(13L));
        FlowTaskDTO task = new FlowTaskDTO();
        task.setTaskName("A企业新节点");
        task.setTaskType(2);
        task.setTaskConfig(config);
        task.setParentId("0");

        FlowConfigDTO dto = new FlowConfigDTO();
        dto.setFlowId(flowId);
        dto.setFlowName("改后流程名");
        dto.setFlowType(52);
        dto.setTaskList(List.of(task));

        flowConfigService.modifyFlowConfig(dto);

        assertEquals(List.of("A企业新节点"), taskNames(flowId, ENTERPRISE_ID), "本企业节点应被覆盖");
        assertEquals(List.of("B企业节点"), taskNames(flowId, ENTERPRISE_ID + 1), "其他企业的节点不应被删除");
        assertEquals("改后流程名", jdbc.queryForObject(
                "SELECT flow_name FROM t_flow WHERE flow_id = ?", String.class, flowId));
    }

    @Test
    @Transactional
    void testModifyFlowConfigNotFound() {
        // 企业归属先于模板校验解析，未登录会先拿到401，所以这里必须先登录才能测到404
        insertEmployee(BASE_ID + 98, "flow_missing");
        loginAs("flow_missing");

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(flowConfig(BASE_ID + 99, 99)));
        System.out.println("流程不存在异常 = " + ex.getReason());
        assertEquals(HttpStatus.NOT_FOUND, ex.getStatusCode());
        assertEquals("流程配置不存在", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigWithoutTaskList() {
        insertEmployee(BASE_ID + 60, "flow_task_null");
        loginAs("flow_task_null");

        // taskList 未传（null）与传空数组语义不同：null 视为漏传直接拒绝
        FlowConfigDTO dto = new FlowConfigDTO();
        dto.setFlowId(insertFlow(BASE_ID + 61, 61));
        dto.setFlowName("付款审核");
        dto.setFlowType(61);

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(dto));
        System.out.println("节点列表为空异常 = " + ex.getReason());
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
        assertEquals("流程节点列表不能为空", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigEmptyTaskListClearsCurrentEnterpriseNodes() {
        insertEmployee(BASE_ID + 62, ENTERPRISE_ID, "flow_clear_a");
        insertEmployee(BASE_ID + 63, ENTERPRISE_ID + 1, "flow_clear_b");

        long flowId = insertFlow(BASE_ID + 64, 64);
        insertFlowTask(BASE_ID + 65, flowId, ENTERPRISE_ID, "A企业节点");
        insertFlowTask(BASE_ID + 66, flowId, ENTERPRISE_ID + 1, "B企业节点");

        loginAs("flow_clear_a");
        flowConfigService.modifyFlowConfig(flowConfig(flowId, 64));

        assertTrue(taskNames(flowId, ENTERPRISE_ID).isEmpty(), "空数组表示清空本企业节点");
        assertEquals(List.of("B企业节点"), taskNames(flowId, ENTERPRISE_ID + 1), "其他企业节点不受影响");
    }

    @Test
    @Transactional
    void testModifyFlowConfigRejectsMissingTaskType() {
        insertEmployee(BASE_ID + 67, "flow_type_null");
        loginAs("flow_type_null");

        FlowTaskDTO task = auditTask("缺少类型的节点");
        task.setTaskType(null);

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(flowConfig(insertFlow(BASE_ID + 68, 68), 68, task)));
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
        assertEquals("流程节点类型不合法", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigRejectsOutOfRangeTaskType() {
        insertEmployee(BASE_ID + 69, "flow_type_bad");
        loginAs("flow_type_bad");

        // 任务类型约定为 1开始 2审核 3网关 4抄送
        FlowTaskDTO task = auditTask("类型越界的节点");
        task.setTaskType(5);

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(flowConfig(insertFlow(BASE_ID + 70, 70), 70, task)));
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
        assertEquals("流程节点类型不合法", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigRejectsOutOfRangeHandlerType() {
        insertEmployee(BASE_ID + 71, "flow_handler_bad");
        loginAs("flow_handler_bad");

        FlowTaskDTO task = auditTask("处理人类型越界的节点");
        task.getTaskConfig().setHandlerType(7);

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(flowConfig(insertFlow(BASE_ID + 72, 72), 72, task)));
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
        assertEquals("流程审批配置处理人填写异常", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigRequiresConfigIdsForSpecifiedHandler() {
        insertEmployee(BASE_ID + 73, "flow_handler_noid");
        loginAs("flow_handler_noid");

        // 指定人员/角色/部门（1/2/3）必须给出审批人ID
        FlowTaskDTO task = auditTask("缺少审批人ID的节点");
        task.getTaskConfig().setHandlerType(2);
        task.getTaskConfig().setConfigIdList(null);

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(flowConfig(insertFlow(BASE_ID + 74, 74), 74, task)));
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
        assertEquals("流程审批配置处理人填写异常", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigRequiresServiceNameForCustomService() {
        insertEmployee(BASE_ID + 75, "flow_handler_service");
        loginAs("flow_handler_service");

        // 自定义服务（6）必须给出服务标识
        FlowTaskDTO task = auditTask("缺少服务标识的节点");
        task.getTaskConfig().setHandlerType(6);
        task.getTaskConfig().setConfigIdList(null);
        task.getTaskConfig().setServiceName("  ");

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowConfigService.modifyFlowConfig(flowConfig(insertFlow(BASE_ID + 76, 76), 76, task)));
        assertEquals(HttpStatus.BAD_REQUEST, ex.getStatusCode());
        assertEquals("流程审批配置处理人填写异常", ex.getReason());
    }

    @Test
    @Transactional
    void testModifyFlowConfigRemapsParentId() {
        insertEmployee(BASE_ID + 80, "flow_parent");
        loginAs("flow_parent");

        long flowId = insertFlow(BASE_ID + 81, 81);
        long oldStartId = BASE_ID + 82;
        long oldAuditId = BASE_ID + 83;
        insertFlowTask(oldStartId, flowId, ENTERPRISE_ID, "开始节点");
        insertFlowTask(oldAuditId, flowId, ENTERPRISE_ID, "审批节点");

        // 前端提交的 parentId 是保存前的旧主键，保存后节点主键会全部重新生成
        FlowTaskDTO start = auditTask("开始节点");
        start.setTaskType(1);
        start.setTaskId(oldStartId);
        start.setParentId("0");
        FlowTaskDTO audit = auditTask("审批节点");
        audit.setTaskId(oldAuditId);
        audit.setParentId(String.valueOf(oldStartId));

        flowConfigService.modifyFlowConfig(flowConfig(flowId, 81, start, audit));

        List<Long> newIds = taskIds(flowId, ENTERPRISE_ID);
        assertEquals(2, newIds.size(), "节点应全删全插");
        assertFalse(newIds.contains(oldStartId), "保存后节点主键应重新生成");
        assertEquals(String.valueOf(newIds.get(0)), parentIdOf(newIds.get(1)),
                "子节点的 parentId 应替换为新生成的父节点主键");
    }

    @Test
    @Transactional
    void testModifyFlowConfigDropsParentNotInTaskList() {
        insertEmployee(BASE_ID + 84, "flow_parent_gone");
        loginAs("flow_parent_gone");

        long flowId = insertFlow(BASE_ID + 85, 85);
        long oldStartId = BASE_ID + 86;
        long oldAuditId = BASE_ID + 87;
        insertFlowTask(oldStartId, flowId, ENTERPRISE_ID, "开始节点");
        insertFlowTask(oldAuditId, flowId, ENTERPRISE_ID, "审批节点");

        // 前端删掉了父节点，只提交子节点，parentId 仍指向已删除的旧主键
        FlowTaskDTO audit = auditTask("审批节点");
        audit.setTaskId(oldAuditId);
        audit.setParentId(String.valueOf(oldStartId));

        flowConfigService.modifyFlowConfig(flowConfig(flowId, 85, audit));

        List<Long> newIds = taskIds(flowId, ENTERPRISE_ID);
        assertEquals(1, newIds.size());
        assertEquals("0", parentIdOf(newIds.get(0)), "父节点已被删除时应落成根节点");
    }

    /**
     * 造一条流程模板
     * @param flowId   流程ID
     * @param flowType 流程类型，t_flow 上有唯一约束
     * @return 流程ID
     */
    private long insertFlow(long flowId, int flowType) {
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, flowType, "测试流程" + flowType, "{}");
        return flowId;
    }

    /**
     * 组装流程配置DTO，不传节点即为空列表（清空节点）
     * @param flowId   流程ID
     * @param flowType 流程类型
     * @param tasks    节点列表
     * @return 流程配置DTO
     */
    private FlowConfigDTO flowConfig(long flowId, int flowType, FlowTaskDTO... tasks) {
        FlowConfigDTO dto = new FlowConfigDTO();
        dto.setFlowId(flowId);
        dto.setFlowName("改后流程名" + flowType);
        dto.setFlowType(flowType);
        dto.setTaskList(List.of(tasks));
        return dto;
    }

    /**
     * 造一个合法的审核节点：指定角色审批
     * @param taskName 节点名称
     * @return 审核节点
     */
    private FlowTaskDTO auditTask(String taskName) {
        TaskConfigDTO config = new TaskConfigDTO();
        config.setHandlerType(2);
        config.setConfigIdList(List.of(13L));

        FlowTaskDTO task = new FlowTaskDTO();
        task.setTaskName(taskName);
        task.setTaskType(2);
        task.setTaskConfig(config);
        task.setParentId("0");
        return task;
    }

    /**
     * 查询指定流程、指定企业下的节点主键
     * @param flowId       流程ID
     * @param enterpriseId 企业ID
     * @return 按主键升序的节点主键
     */
    private List<Long> taskIds(long flowId, long enterpriseId) {
        return jdbc.queryForList("""
                SELECT task_id FROM t_flow_task
                WHERE flow_id = ? AND enterprise_id = ?
                ORDER BY task_id
                """, Long.class, flowId, enterpriseId);
    }

    /**
     * 查询节点的上级节点ID
     * @param taskId 节点ID
     * @return 上级节点ID
     */
    private String parentIdOf(long taskId) {
        return jdbc.queryForObject(
                "SELECT parent_ids FROM t_flow_task WHERE task_id = ?", String.class, taskId);
    }

    /**
     * 查询指定流程、指定企业下的节点名称
     * @param flowId       流程ID
     * @param enterpriseId 企业ID
     * @return 按主键升序的节点名称
     */
    private List<String> taskNames(long flowId, long enterpriseId) {
        return jdbc.queryForList("""
                SELECT task_name FROM t_flow_task
                WHERE flow_id = ? AND enterprise_id = ?
                ORDER BY task_id
                """, String.class, flowId, enterpriseId);
    }

    /**
     * 造一条指定企业的流程节点
     * @param taskId       节点ID
     * @param flowId       流程ID
     * @param enterpriseId 企业ID
     * @param taskName     节点名称
     */
    private void insertFlowTask(long taskId, long flowId, long enterpriseId, String taskName) {
        jdbc.update("""
                INSERT INTO t_flow_task (task_id, flow_id, enterprise_id, task_name, task_type, task_config, parent_ids)
                VALUES (?, ?, ?, ?, ?, ?, ?)
                """, taskId, flowId, enterpriseId, taskName, 2, "{}", "0");
    }
}
