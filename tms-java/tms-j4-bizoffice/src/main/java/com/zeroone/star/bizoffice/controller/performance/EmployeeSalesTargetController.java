package com.zeroone.star.bizoffice.controller.performance;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.performance.EmployeeSalesTargetService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetModifyDTO;
import com.zeroone.star.project.enums.ResultStatus;
import lombok.RequiredArgsConstructor;
import com.zeroone.star.project.j4.bizoffice.performance.EmployeeSalesTargetApis;
import com.zeroone.star.project.query.j4.bizoffice.performance.EmployeeSalesTargetQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.performance.EmployeeSalesTargetVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：员工业绩目标管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 友人帐
 * @version 1.0.0
 */
@RestController
@RequestMapping("/performance/sales-target")
@Tag(name = "员工业绩", description = "员工业绩目标管理接口")
@RequiredArgsConstructor
public class EmployeeSalesTargetController implements EmployeeSalesTargetApis {

    private final EmployeeSalesTargetService service;

    /**
     * 新建业绩目标
     * @param dto 业绩目标新增数据
     * @return 新增业绩目标的主键ID
     */
    @Operation(summary = "新建业绩目标",
            description = "为指定员工新建某年某月的业绩目标：员工ID + 年月唯一，重复设置请走修改接口；返回新增业绩目标的主键ID")
    @OperateLog(module = "员工业绩", content = "新建业绩目标")
    @PostMapping("add-sales-target")
    @Override
    public JsonVO<Long> addEmployeeSalesTarget(@Validated @RequestBody EmployeeSalesTargetAddDTO dto) {
        return JsonVO.success(service.add(dto));
    }

    /**
     * 修改业绩目标
     * @param dto 业绩目标修改数据
     * @return 修改的业绩目标主键ID
     */
    @Operation(summary = "修改业绩目标",
            description = "按业绩目标ID修改员工、年月、目标金额与备注；返回被修改的业绩目标主键ID")
    @OperateLog(module = "员工业绩", content = "修改业绩目标")
    @PutMapping("modify-sales-target")
    @Override
    public JsonVO<Long> modifyEmployeeSalesTarget(@Validated @RequestBody EmployeeSalesTargetModifyDTO dto) {
        return JsonVO.success(service.modify(dto));
    }

    /**
     * 删除业绩目标
     * @param targetId 待删除的业绩目标ID
     * @return 删除的业绩目标主键ID
     */
    @Operation(summary = "删除业绩目标",
            description = "按业绩目标ID删除业绩目标，返回被删除的主键ID")
    @OperateLog(module = "员工业绩", content = "删除业绩目标")
    @DeleteMapping("remove-sales-target/{targetId}")
    @Override
    public JsonVO<Long> removeEmployeeSalesTarget(
            @Parameter(description = "业绩目标ID", required = true, example = "1")
            @PathVariable("targetId") Long targetId) {
        return JsonVO.success(service.remove(targetId));
    }

    /**
     * 获取业绩目标列表（条件+分页）
     * @param query 员工姓名关键词、年份、月份及分页参数
     * @return 分页后的业绩目标列表
     */
    @Operation(summary = "获取业绩目标列表（条件+分页）",
            description = "按员工姓名关键字（模糊匹配）、年份、月份分页查询业绩目标，返回员工、年月、目标金额与创建/更新时间")
    @GetMapping("query-sales-target-page")
    @Override
    public JsonVO<PageDTO<EmployeeSalesTargetVO>> queryEmployeeSalesTargetPage(@Validated EmployeeSalesTargetQuery query) {
        return JsonVO.success(service.pageList(query));
    }

    /**
     * 获取业绩目标详情
     * @param targetId 业绩目标ID
     * @return 业绩目标详情
     */
    @Operation(summary = "获取业绩目标详情",
            description = "按业绩目标ID查询详情，返回员工信息、年月、目标金额与备注")
    @GetMapping("query-sales-target-detail")
    @Override
    public JsonVO<EmployeeSalesTargetVO> queryEmployeeSalesTargetDetail(
            @Parameter(description = "业绩目标ID", required = true, example = "1")
            @RequestParam("targetId") Long targetId) {
        return JsonVO.success(service.getDetail(targetId));
    }
}
