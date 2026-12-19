package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowTaskService;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.flowconfig.FlowTaskVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：流程节点详情查询服务测试
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class FlowTaskTest extends AbstractBizofficeTest {

    @Resource
    IFlowTaskService flowTaskService;

    @Test
    @Transactional
    void testQueryFlowDetail() {
        insertEmployee(BASE_ID + 29, "flow_viewer");
        loginAs("flow_viewer");

        long flowId = BASE_ID + 30;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 30, "油卡充值审核", "{}");
        // 三个节点分别覆盖：合法JSON、空串、非法JSON；第二个节点挂在上一个节点下，验证 parentId 回填
        insertFlowTask(BASE_ID + 31, flowId, "开始节点", 1, "{\"handlerType\":2,\"configIdList\":[13]}", "0");
        insertFlowTask(BASE_ID + 32, flowId, "审批节点", 2, "", String.valueOf(BASE_ID + 31));
        insertFlowTask(BASE_ID + 33, flowId, "抄送节点", 4, "not-json", String.valueOf(BASE_ID + 32));

        List<FlowDetailVO> result = flowTaskService.queryFlowDetail(flowId);
        assertNotNull(result);
        assertEquals(1, result.size());

        FlowDetailVO detail = result.get(0);
        System.out.println(JSONUtil.toJsonPrettyStr(detail));
        assertEquals(flowId, detail.getFlowId());
        assertEquals(3, detail.getTaskList().size());

        FlowTaskVO first = detail.getTaskList().get(0);
        assertNotNull(first.getTaskConfig(), "合法JSON应解析为TaskConfigVO");
        assertEquals(2, first.getTaskConfig().getHandlerType());
        assertEquals(List.of(13L), first.getTaskConfig().getConfigIdList());
        assertEquals("0", first.getParentId(), "根节点的父节点应为0");
        assertEquals(String.valueOf(BASE_ID + 31), detail.getTaskList().get(1).getParentId(),
                "父节点ID应回填为 parentIds 列的值");

        assertNull(detail.getTaskList().get(1).getTaskConfig(), "空串不应解析出配置");
        assertNull(detail.getTaskList().get(2).getTaskConfig(), "非法JSON不应解析出配置");
    }

    @Test
    void testQueryFlowDetailNotFound() {
        // 模板校验先于企业校验，所以不登录也会先拿到404
        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowTaskService.queryFlowDetail(BASE_ID + 39));
        System.out.println("不存在的流程异常 = " + ex.getReason());
        assertEquals(HttpStatus.NOT_FOUND, ex.getStatusCode());
        assertEquals("流程配置不存在", ex.getReason());
    }

    @Test
    @Transactional
    void testQueryFlowDetailAnonymous() {
        long flowId = BASE_ID + 40;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 40, "收款审核", "{}");
        anonymous();

        ResponseStatusException ex = assertThrows(ResponseStatusException.class,
                () -> flowTaskService.queryFlowDetail(flowId));
        System.out.println("未登录异常 = " + ex.getReason());
        assertEquals(HttpStatus.UNAUTHORIZED, ex.getStatusCode());
    }

    @Test
    @Transactional
    void testQueryFlowDetailNotConfigured() {
        insertEmployee(BASE_ID + 41, "flow_new");
        loginAs("flow_new");

        // 模板存在但该企业没有配过节点
        long flowId = BASE_ID + 42;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 42, "运单调度审核", "{}");

        List<FlowDetailVO> result = flowTaskService.queryFlowDetail(flowId);
        assertEquals(1, result.size());
        assertTrue(result.get(0).getTaskList().isEmpty(), "企业未配置时应返回空节点列表");
    }

    @Test
    @Transactional
    void testQueryFlowDetailIsolatesEnterprise() {
        insertEmployee(BASE_ID + 43, ENTERPRISE_ID, "flow_ent_a");
        insertEmployee(BASE_ID + 44, ENTERPRISE_ID + 1, "flow_ent_b");

        long flowId = BASE_ID + 45;
        jdbc.update("INSERT INTO t_flow (flow_id, flow_type, flow_name, flow_config) VALUES (?, ?, ?, ?)",
                flowId, 45, "付款审核", "{}");
        insertFlowTask(BASE_ID + 46, flowId, ENTERPRISE_ID, "A企业节点", 2, "{}", "0");
        insertFlowTask(BASE_ID + 47, flowId, ENTERPRISE_ID + 1, "B企业节点", 2, "{}", "0");

        loginAs("flow_ent_a");
        List<FlowTaskVO> nodesOfA = flowTaskService.queryFlowDetail(flowId).get(0).getTaskList();
        assertEquals(1, nodesOfA.size(), "只应返回本企业的节点");
        assertEquals("A企业节点", nodesOfA.get(0).getTaskName());

        loginAs("flow_ent_b");
        List<FlowTaskVO> nodesOfB = flowTaskService.queryFlowDetail(flowId).get(0).getTaskList();
        assertEquals(1, nodesOfB.size(), "只应返回本企业的节点");
        assertEquals("B企业节点", nodesOfB.get(0).getTaskName());
    }

    private void insertFlowTask(long taskId, long flowId, String taskName, int taskType, String taskConfig,
                                String parentId) {
        insertFlowTask(taskId, flowId, ENTERPRISE_ID, taskName, taskType, taskConfig, parentId);
    }

    private void insertFlowTask(long taskId, long flowId, long enterpriseId, String taskName, int taskType,
                                String taskConfig, String parentId) {
        jdbc.update("""
                INSERT INTO t_flow_task (task_id, flow_id, enterprise_id, task_name, task_type, task_config, parent_ids)
                VALUES (?, ?, ?, ?, ?, ?, ?)
                """, taskId, flowId, enterpriseId, taskName, taskType, taskConfig, parentId);
    }
}
