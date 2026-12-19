package com.zeroone.star.project.j7.maintain;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceBatchDeleteDTO;
import com.zeroone.star.project.dto.j7.maintain.InsuranceModifyDTO;
import com.zeroone.star.project.query.j7.maintain.InsuranceQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.maintain.InsuranceVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.servlet.http.HttpServletResponse;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

/**
 * <p>
 * 描述：维保管理-保险管理接口契约
 * </p>
 * <p></p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author yuji
 * @version 1.0.0
 */
@Tag(name = "保险管理", description = "保险信息分页查询、新增、编辑、批量删除和导出")
public interface InsuranceApis {

    /**
     * 条件分页查询保险列表
     *
     * @param query 查询条件
     * @return 保险分页数据
     */
    @Operation(summary = "获取保险列表",
            description = "按保单号、保险类型、保险对象类型、保险公司和到期日期范围分页查询")
    @GetMapping("/page/query")
    JsonVO<PageDTO<InsuranceVO>> queryInsurancePage(@Valid InsuranceQuery query);

    /**
     * 新增保险信息
     *
     * @param dto 新增数据
     * @return 新增结果
     */
    @Operation(summary = "新增保险")
    @PostMapping("/add")
    JsonVO<Void> addInsurance(@RequestBody @Valid InsuranceAddDTO dto);

    /**
     * 编辑保险信息
     *
     * @param dto 修改数据
     * @return 修改结果
     */
    @Operation(summary = "编辑保险")
    @PutMapping("/modify")
    JsonVO<Void> modifyInsurance(@RequestBody @Valid InsuranceModifyDTO dto);

    /**
     * 批量删除保险信息
     *
     * @param dto 待删除的保险ID列表
     * @return 删除结果
     */
    @Operation(summary = "批量删除保险", description = "按保险ID列表执行批量软删除")
    @DeleteMapping("/delete")
    JsonVO<Void> removeInsurance(@RequestBody @Valid InsuranceBatchDeleteDTO dto);

    /**
     * 按当前筛选条件导出保险列表
     *
     * @param query    查询条件
     * @param response HTTP响应
     */
    @Operation(summary = "导出保险列表", description = "按与列表相同的筛选条件导出Excel，不分页")
    @GetMapping("/export")
    void exportInsurance(InsuranceQuery query,
                         @Parameter(hidden = true) HttpServletResponse response);
}
