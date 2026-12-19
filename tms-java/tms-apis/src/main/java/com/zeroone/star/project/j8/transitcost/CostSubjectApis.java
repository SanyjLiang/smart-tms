package com.zeroone.star.project.j8.transitcost;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectDTO;
import com.zeroone.star.project.query.j8.transitcost.CostSubjectQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectNameVO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.responses.ApiResponses;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;

import java.util.List;

/**
 * <p>
 * 描述：费用科目API接口
 * </p>
 * <p>对应表 t_car_cost_category</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 长梦
 * @version 1.0.0
 */
@Tag(name = "费用科目", description = "费用科目名称列表、条件分页查询、新增、修改、删除")
@ApiResponses({
        @ApiResponse(responseCode = "200", description = "成功，body.code=10000"),
        @ApiResponse(responseCode = "9995", description = "参数校验失败，HTTP 200，body.code=9995，body.data 为 [字段名]提示"),
        @ApiResponse(responseCode = "9999", description = "业务失败，HTTP 200，body.code=9999，body.message 为失败原因"),
        @ApiResponse(responseCode = "9994", description = "服务器内部错误，HTTP 200，body.code=9994"),
        @ApiResponse(responseCode = "401", description = "未登录或 TOKEN 已过期，body.code=401")
})
public interface CostSubjectApis {

    @Operation(summary = "获取费用科目名称列表")
    @GetMapping(value = "query-costsubject-name-list", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<List<CostSubjectNameVO>> queryCostSubjectNameList();

    @Operation(summary = "获取费用科目列表(条件+分页)")
    @GetMapping(value = "costsubject", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<PageDTO<CostSubjectVO>> queryCostSubjectList(CostSubjectQuery query);

    @Operation(summary = "新增费用科目")
    @PostMapping(value = "costsubject", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Long> addCostSubject(@RequestBody @Valid CostSubjectAddDTO dto);

    @Operation(summary = "修改费用科目")
    @PutMapping(value = "costsubject", consumes = MediaType.APPLICATION_JSON_VALUE, produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> modifyCostSubject(@RequestBody @Valid CostSubjectDTO dto);

    @Operation(summary = "删除费用科目")
    @DeleteMapping(value = "costsubject/{id}", produces = MediaType.APPLICATION_JSON_VALUE)
    JsonVO<Void> deleteCostSubject(@PathVariable("id") Long id);
}