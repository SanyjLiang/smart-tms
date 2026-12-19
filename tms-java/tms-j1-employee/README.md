# his-j1-employee

组织结构模块

## 主启动类

`com.zeroone.star.employee.EmployeeApplication`

## 接口文档网址

http://localhost:10202/enterprise-office/organization/doc.html

## 相关表

这些组织结构业务涉及的表，中可以整理为：

| 业务范围                    | 涉及的表 |
|-------------------------|---|
| 部门名称树、部门详情、新增、修改、删除     | `t_oa_enterprise`、`t_department`、`t_employee` |
| 员工列表、员工详情、新增、修改、删除、调整部门 | `t_oa_enterprise`、`t_department`、`t_employee`、`t_role`、`t_role_employee` |
| 获取权限、设置权限               | `t_employee`、`t_role`、`t_role_employee`、`t_menu`、`t_role_menu`、`t_employee_menu` |
| 设置角色数据权限（不一定需要）         | `t_role_data_scope` |
| 重置密码、启用/禁用员工            | `t_employee` |
| 记录操作日志                  | `t_operate_log` |

去重后的主要表名：

```text
t_oa_enterprise
t_department
t_employee
t_role
t_role_employee
t_menu
t_role_menu
t_employee_menu
t_role_data_scope
t_operate_log
```

其中：

- `t_menu` 同时存储菜单、按钮权限及权限标识，不需要单独的 `t_permission`。
- `t_role_menu` 存储角色默认权限。
- `t_employee_menu` 存储员工个人权限覆盖。
- `t_role_employee` 存储员工与角色的关联。
- `t_role_data_scope` 只在需要设置数据范围权限时使用。
- `t_operate_log` 只在需要记录操作日志时使用。
- 当前 SQL 中没有 `t_position`，因此岗位相关流程缺少独立的岗位表。