package com.zeroone.star.project.query.j1.employee;

import com.zeroone.star.project.query.PageQuery;
import io.swagger.v3.oas.annotations.media.Schema;
import jakarta.validation.constraints.Size;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.util.List;

/**
 * <p>
 * 描述：员工分页查询条件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * <p>说明：分页字段沿用项目公共分页对象 PageQuery（pageIndex 对应原接口的 pageNum）。</p>
 * @author gffish
 * @version 1.0.0
 */
@Getter
@Setter
@ToString(callSuper = true)
@Schema(description = "员工分页查询条件")
public class EmployeeQuery extends PageQuery {

    @Size(max = 20, message = "关键字长度不能超过20")
    @Schema(description = "关键字，按姓名/手机号/登录账号模糊搜索", example = "张")
    private String keyword;

    @Schema(description = "部门ID，传入后会查询该部门及所有下级部门", example = "100")
    private Long departmentId;

    @Schema(description = "部门ID集合（内部使用）", hidden = true)
    private List<Long> departmentIdList;

    @Schema(description = "是否禁用", example = "false")
    private Boolean disabledFlag;

    @Schema(description = "是否离职", example = "false")
    private Boolean leaveFlag;

    @Size(max = 99, message = "一次最多查询99个员工")
    @Schema(description = "员工ID集合")
    private List<Long> employeeIdList;

    @Schema(description = "角色ID", example = "1")
    private Long roleId;

    @Schema(description = "是否查询总条数", example = "true")
    private Boolean searchCount;

    @Schema(description = "排序集合，最多10个")
    private List<SortItem> sortItemList;


    // private Long enterpriseId;
    // private Boolean deletedFlag; // 是否查询删除项
}
