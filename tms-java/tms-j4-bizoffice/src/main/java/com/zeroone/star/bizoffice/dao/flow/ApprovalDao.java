// 输入：JdbcTemplate 与员工、审批和任务的查询或更新条件。
// 输出：数据库查询结果和审批状态更新行数。
// 位置：审批数据访问层。变更时同步更新本说明及所在目录的 README。
package com.zeroone.star.bizoffice.dao.flow;

import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import java.util.List;
import java.util.Optional;
import java.util.stream.Collectors;
import lombok.RequiredArgsConstructor;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.stereotype.Repository;

@Repository
@RequiredArgsConstructor
public class ApprovalDao {
    private final JdbcTemplate jdbc;

    public record Instance(long id, long enterpriseId, long initiatorId, String initiatorName,
                           int type, int status, long businessId, String businessCode, long currentTaskId, String finishTime) {}

    public record EmployeeIdentity(long employeeId, long enterpriseId) {}

    public record TimelineRow(long instanceTaskId, String taskName, String handlerNames, int status, String remark, String finishTime) {}

    public record CommentRow(String creatorName, String content, String createTime) {}

    public record TaskRow(long instanceTaskId, long instanceId, int auditStatus, String handlers, int handleFlag) {}

    public List<EmployeeIdentity> findActiveEmployees(String loginName) {
        return jdbc.query("""
                SELECT employee_id, enterprise_id FROM t_employee
                WHERE login_name = ? AND disabled_flag = 0 AND leave_flag = 0 AND deleted_flag = 0
                LIMIT 2
                """, (row, index) -> new EmployeeIdentity(row.getLong("employee_id"), row.getLong("enterprise_id")),
                loginName);
    }

    public Optional<Instance> find(long id, long enterpriseId, boolean lock) {
        String sql = """
                SELECT f.*, e.actual_name AS initiator_name FROM t_flow_instance f
                LEFT JOIN t_employee e ON e.employee_id = f.initiator_id AND e.enterprise_id = f.enterprise_id
                WHERE f.instance_id = ? AND f.enterprise_id = ?
                """;
        return jdbc.query(lock ? sql + " FOR UPDATE" : sql, (row, index) -> new Instance(
                row.getLong("instance_id"), row.getLong("enterprise_id"), row.getLong("initiator_id"),
                row.getString("initiator_name"), row.getInt("flow_type"), row.getInt("audit_status"),
                row.getLong("business_id"), row.getString("business_code"), row.getLong("current_task_id"),
                row.getString("finish_time")),
                id, enterpriseId).stream().findFirst();
    }

    public boolean isParticipant(Instance approval, long employeeId) {
        return Boolean.TRUE.equals(jdbc.queryForObject("""
                SELECT EXISTS (
                    SELECT 1 FROM t_flow_instance_task t
                    WHERE t.instance_id = ? AND t.enterprise_id = ?
                      AND (t.handle_flag = 1 OR t.task_id = ?)
                      AND FIND_IN_SET(?, t.handlers) > 0
                    UNION ALL
                    SELECT 1 FROM t_flow_instance_task_record r
                    WHERE r.instance_id = ? AND r.enterprise_id = ? AND r.handler = ?
                )
                """, Boolean.class, approval.id(), approval.enterpriseId(), approval.currentTaskId(),
                Long.toString(employeeId), approval.id(), approval.enterpriseId(), employeeId));
    }

    public List<TimelineRow> listTimeline(Instance approval) {
        return jdbc.query("""
                SELECT t.instance_task_id, t.task_name, COALESCE(r.handler_names, t.handler_names) AS handler_names,
                       t.audit_status, t.audit_remark, t.finish_time
                FROM t_flow_instance_task t
                LEFT JOIN (
                    SELECT a.task_id, GROUP_CONCAT(DISTINCT e.actual_name ORDER BY e.actual_name SEPARATOR ', ') AS handler_names
                    FROM t_flow_instance_task_record a
                    JOIN t_employee e ON e.employee_id = a.handler AND e.enterprise_id = a.enterprise_id
                    WHERE a.instance_id = ? AND a.enterprise_id = ?
                    GROUP BY a.task_id
                ) r ON r.task_id = t.task_id
                WHERE t.instance_id = ? AND t.enterprise_id = ?
                ORDER BY t.create_time, t.instance_task_id
                """, (row, index) -> new TimelineRow(row.getLong("instance_task_id"), row.getString("task_name"),
                row.getString("handler_names"), row.getInt("audit_status"), row.getString("audit_remark"),
                row.getString("finish_time")),
                approval.id(), approval.enterpriseId(), approval.id(), approval.enterpriseId());
    }

    public List<CommentRow> listComments(Instance approval) {
        return jdbc.query("""
                SELECT e.actual_name, c.content, c.create_time
                FROM t_flow_insance_comment c
                LEFT JOIN t_employee e ON e.employee_id = c.creator AND e.enterprise_id = c.enterprise_id
                WHERE c.instance_id = ? AND c.enterprise_id = ? AND c.deleted_flag = 0
                ORDER BY c.create_time, c.comment_id
                """, (row, index) -> new CommentRow(row.getString("actual_name"), row.getString("content"),
                row.getString("create_time")), approval.id(), approval.enterpriseId());
    }

    public Optional<Long> findInstanceTaskId(Instance approval, long taskId) {
        return jdbc.query("""
                SELECT instance_task_id FROM t_flow_instance_task
                WHERE instance_id = ? AND enterprise_id = ? AND task_id = ?
                """, (row, index) -> row.getLong("instance_task_id"),
                approval.id(), approval.enterpriseId(), taskId).stream().findFirst();
    }

    public void insertComment(Instance approval, long instanceTaskId, long employeeId, String content) {
        jdbc.update("""
                INSERT INTO t_flow_insance_comment
                    (comment_id, instance_id, enterprise_id, instance_task_id, creator, content)
                VALUES (?, ?, ?, ?, ?, ?)
                """, IdWorker.getId(), approval.id(), approval.enterpriseId(), instanceTaskId, employeeId, content);
    }

    public int updateInstanceStatus(Instance approval, int expectedStatus, int newStatus) {
        return jdbc.update("""
                UPDATE t_flow_instance SET audit_status = ?, finish_time = CURRENT_TIMESTAMP
                WHERE instance_id = ? AND enterprise_id = ? AND audit_status = ?
                """, newStatus, approval.id(), approval.enterpriseId(), expectedStatus);
    }

    public void updatePendingTasksStatus(Instance approval, int newStatus) {
        jdbc.update("""
                UPDATE t_flow_instance_task
                SET audit_status = ?, finish_time = CURRENT_TIMESTAMP
                WHERE instance_id = ? AND enterprise_id = ? AND audit_status IN (1, 2)
                """, newStatus, approval.id(), approval.enterpriseId());
    }

    /**
     * 按任务ID批量查询任务（用于审核前校验，限定当前企业）
     */
    public List<TaskRow> findTasks(List<Long> instanceTaskIds, long enterpriseId) {
        if (instanceTaskIds == null || instanceTaskIds.isEmpty()) {
            return List.of();
        }
        String placeholders = instanceTaskIds.stream().map(id -> "?").collect(Collectors.joining(","));
        String sql = "SELECT instance_task_id, instance_id, audit_status, handlers, handle_flag "
                + "FROM t_flow_instance_task WHERE instance_task_id IN (" + placeholders + ") AND enterprise_id = ?";
        Object[] args = new Object[instanceTaskIds.size() + 1];
        for (int i = 0; i < instanceTaskIds.size(); i++) {
            args[i] = instanceTaskIds.get(i);
        }
        args[args.length - 1] = enterpriseId;
        return jdbc.query(sql, (row, index) -> new TaskRow(
                row.getLong("instance_task_id"), row.getLong("instance_id"),
                row.getInt("audit_status"), row.getString("handlers"), row.getInt("handle_flag")), args);
    }

    /**
     * 判断当前员工是否为该任务的合法处理人（已处理或仍在处理人列表中）
     */
    public boolean isTaskHandler(long instanceTaskId, long enterpriseId, long employeeId) {
        return Boolean.TRUE.equals(jdbc.queryForObject("""
                SELECT EXISTS (
                    SELECT 1 FROM t_flow_instance_task
                    WHERE instance_task_id = ? AND enterprise_id = ?
                      AND (handle_flag = 1 OR FIND_IN_SET(?, handlers) > 0)
                )
                """, Boolean.class, instanceTaskId, enterpriseId, Long.toString(employeeId)));
    }

    /**
     * 更新任务审核状态（CAS：仅当状态等于期望值时更新），返回受影响行数
     */
    public int updateTaskStatus(long instanceTaskId, long enterpriseId, int expectedStatus, int newStatus, String remark) {
        return jdbc.update("""
                UPDATE t_flow_instance_task
                SET audit_status = ?, audit_remark = ?, finish_time = CURRENT_TIMESTAMP
                WHERE instance_task_id = ? AND enterprise_id = ? AND audit_status = ?
                """, newStatus, remark, instanceTaskId, enterpriseId, expectedStatus);
    }

    /**
     * 统计指定实例下仍处于待审/审核中的任务数
     */
    public int countPendingTasks(long instanceId, long enterpriseId) {
        Integer count = jdbc.queryForObject("""
                SELECT COUNT(*) FROM t_flow_instance_task
                WHERE instance_id = ? AND enterprise_id = ? AND audit_status IN (1, 2)
                """, Integer.class, instanceId, enterpriseId);
        return count == null ? 0 : count;
    }

    /**
     * 按实例ID更新实例审批状态
     */
    public int updateInstanceStatusById(long instanceId, long enterpriseId, int newStatus) {
        return jdbc.update("""
                UPDATE t_flow_instance SET audit_status = ?, finish_time = CURRENT_TIMESTAMP
                WHERE instance_id = ? AND enterprise_id = ?
                """, newStatus, instanceId, enterpriseId);
    }
}
