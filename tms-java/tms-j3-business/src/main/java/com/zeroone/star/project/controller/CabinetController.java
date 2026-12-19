package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.service.CabinetService;
import com.zeroone.star.project.vo.j3.cabinet.CabinetNameVO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetAddDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetDTO;
import com.zeroone.star.project.j3.cabinet.CabinetApis;
import com.zeroone.star.project.query.j3.cabinet.CabinetQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.cabinet.CabinetVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import java.util.List;

/**
 * <p>
 * 描述：柜型前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@Validated
@RestController
@Tag(name = "柜型", description = "业务资料 - 柜型管理")
@RequestMapping("/cabinet")
public class CabinetController implements CabinetApis {
    @Resource
    CabinetService cabinetService;
    /*
    负责人：祝鸣泽
     */
    @GetMapping("query-names")
    @Operation(summary = "获取柜型名称列表", description = "供下游表单下拉选择使用，只返回编号和名称")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CabinetNameListResponse.class),
                    examples = @ExampleObject(name = "柜型名称列表响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": [
                                {
                                  "cabinetId": 1,
                                  "cabinetName": "40HQ"
                                }
                              ]
                            }
                            """)))
    @Override
    public JsonVO<List<CabinetNameVO>> queryCabinetNames() {
        return JsonVO.success(cabinetService.queryCabinetList());
    }

    @GetMapping("query-list")
    @Operation(summary = "获取柜型列表（条件+分页）", description = "支持关键字、创建时间范围、禁用状态筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CabinetPageResponse.class),
                    examples = @ExampleObject(name = "柜型分页查询响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": {
                                "pageIndex": 1,
                                "pageSize": 10,
                                "total": 1,
                                "pages": 1,
                                "rows": [
                                  {
                                    "cabinetId": 1,
                                    "cabinetName": "40HQ",
                                    "tare": 3800,
                                    "defaultFlag": 0,
                                    "disabledFlag": 0,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<CabinetVO>> queryCabinetList(@Valid @ParameterObject CabinetQuery query) {
        try {
            return JsonVO.success(cabinetService.pageList(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-cabinet")
    @Operation(summary = "新增柜型", description = "柜型名称与柜型皮重必填；柜型被订单引用时不允许删除")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增柜型请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增柜型请求", value = """
                            {
                              "cabinetName": "40HQ",
                              "tare": 3800,
                              "defaultFlag": 0,
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CabinetIdResponse.class),
                    examples = @ExampleObject(name = "新增柜型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addCabinet(@Valid @RequestBody CabinetAddDTO dto) {
        try {
            return JsonVO.success(cabinetService.addCabinet(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PutMapping("modify-cabinet")
    @Operation(summary = "修改柜型", description = "根据cabinetId更新柜型信息，柜型名称与柜型皮重必填；柜型被订单引用时不允许删除")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改柜型请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改柜型请求", value = """
                            {
                              "cabinetId": 1,
                              "cabinetName": "40HQ",
                              "tare": 3800,
                              "defaultFlag": 0,
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CabinetIdResponse.class),
                    examples = @ExampleObject(name = "修改柜型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyCabinet(@Valid @RequestBody CabinetDTO dto) {
        try {
            return JsonVO.success(cabinetService.modifyCabinet(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @DeleteMapping("remove-cabinet")
    @Operation(summary = "删除柜型", description = "支持批量删除，被订单引用的柜型不允许删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CabinetRemoveResponse.class),
                    examples = @ExampleObject(name = "删除柜型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1001,1002]}")))
    @Override
    public JsonVO<List<Long>> removeCabinet(
            @Parameter(description = "要删除的柜型编号，多个用英文逗号分隔", required = true, example = "1001,1002")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(cabinetService.removeCabinets(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的柜型名称列表响应结构。
     */
    public static class CabinetNameListResponse extends JsonVO<List<CabinetNameVO>> {
    }

    /**
     * Knife4j 使用的柜型分页响应结构。
     */
    public static class CabinetPageResponse extends JsonVO<PageDTO<CabinetVO>> {
    }

    /**
     * Knife4j 使用的柜型编号响应结构。
     */
    public static class CabinetIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class CabinetRemoveResponse extends JsonVO<List<Long>> {
    }
}
