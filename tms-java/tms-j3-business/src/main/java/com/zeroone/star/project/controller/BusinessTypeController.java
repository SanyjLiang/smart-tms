package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.service.IBusinessTypeService;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeNameVO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeAddDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeDTO;
import com.zeroone.star.project.j3.businesstype.BusinessTypeApis;
import com.zeroone.star.project.query.j3.businesstype.BusinessTypeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import lombok.RequiredArgsConstructor;
import java.util.List;

/**
 * <p>
 * 描述：业务类型前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@RequiredArgsConstructor
@Validated
@RestController
@Tag(name = "业务类型", description = "业务资料 - 业务类型管理")
@RequestMapping("/business-type")
public class BusinessTypeController implements BusinessTypeApis {

    private final IBusinessTypeService businessTypeService;

    @GetMapping("query-names")
    @Operation(summary = "获取业务类型名称列表", description = "供下游表单下拉选择使用，返回编号、名称和业务代码")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessTypeNameListResponse.class),
                    examples = @ExampleObject(name = "业务类型名称列表响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": [
                                {
                                  "businessTypeId": 1,
                                  "businessTypeName": "出口海运",
                                  "businessTypeCode": "EXPORT_SEA"
                                }
                              ]
                            }
                            """)))
    @Override
    public JsonVO<List<BusinessTypeNameVO>> queryBusinessTypeNames() {
        return JsonVO.success(businessTypeService.listNames());
    }

    @GetMapping("query-list")
    @Operation(summary = "获取业务类型列表（条件+分页）", description = "支持关键字、创建时间范围、禁用状态与运输类型筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessTypePageResponse.class),
                    examples = @ExampleObject(name = "业务类型分页查询响应", value = """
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
                                    "businessTypeId": 1,
                                    "businessTypeName": "出口海运",
                                    "businessTypeCode": "EXPORT_SEA",
                                    "tripType": 1,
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
    public JsonVO<PageDTO<BusinessTypeVO>> queryBusinessTypeList(@Valid @ParameterObject BusinessTypeQuery query) {
        try {
            return JsonVO.success(businessTypeService.pageList(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-business-type")
    @Operation(summary = "新增业务类型", description = "业务类型名称与业务代码必填，业务代码不可重复")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增业务类型请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增业务类型请求", value = """
                            {
                              "businessTypeName": "出口海运",
                              "businessTypeCode": "EXPORT_SEA",
                              "tripType": 1,
                              "defaultFlag": 0,
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessTypeIdResponse.class),
                    examples = @ExampleObject(name = "新增业务类型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addBusinessType(@Valid @RequestBody BusinessTypeAddDTO dto) {
        try {
            return JsonVO.success(businessTypeService.add(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PutMapping("modify-business-type")
    @Operation(summary = "修改业务类型", description = "根据businessTypeId更新业务类型信息，业务类型名称与业务代码必填，业务代码不可重复")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改业务类型请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改业务类型请求", value = """
                            {
                              "businessTypeId": 1,
                              "businessTypeName": "出口海运",
                              "businessTypeCode": "EXPORT_SEA",
                              "tripType": 1,
                              "defaultFlag": 0,
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessTypeIdResponse.class),
                    examples = @ExampleObject(name = "修改业务类型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyBusinessType(@Valid @RequestBody BusinessTypeDTO dto) {
        try {
            return JsonVO.success(businessTypeService.modify(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @DeleteMapping("remove-business-type")
    @Operation(summary = "删除业务类型", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessTypeRemoveResponse.class),
                    examples = @ExampleObject(name = "删除业务类型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeBusinessType(
            @Parameter(description = "要删除的业务类型编号", required = true, example = "[1,2]")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(businessTypeService.remove(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的业务类型名称列表响应结构。
     */
    public static class BusinessTypeNameListResponse extends JsonVO<List<BusinessTypeNameVO>> {
    }

    /**
     * Knife4j 使用的业务类型分页响应结构。
     */
    public static class BusinessTypePageResponse extends JsonVO<PageDTO<BusinessTypeVO>> {
    }

    /**
     * Knife4j 使用的业务类型编号响应结构。
     */
    public static class BusinessTypeIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class BusinessTypeRemoveResponse extends JsonVO<List<Long>> {
    }
}
