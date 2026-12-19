package com.zeroone.star.project.controller;

import com.zeroone.star.project.service.IContractTemplateService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateNameVO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateAddDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateDTO;
import com.zeroone.star.project.query.j3.contracttemplate.ContractTemplateQuery;
import com.zeroone.star.project.j3.contracttemplate.ContractTemplateApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotNull;
import jakarta.validation.constraints.Positive;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 描述：合同模板前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @version 1.0.0
 */
@Slf4j
@RequiredArgsConstructor
@Validated
@RestController
@Tag(name = "合同模板", description = "业务资料 - 合同模板管理")
@RequestMapping("/contract-template")
public class ContractTemplateController implements ContractTemplateApis {

    private final IContractTemplateService contractTemplateService;

    @GetMapping("query-names")
    @Operation(summary = "获取合同模板名称列表", description = "供下游表单下拉选择使用，只返回编号和名称")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTemplateNameListResponse.class),
                    examples = @ExampleObject(name = "合同模板名称列表响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": [
                                { "templateId": 1, "templateName": "标准出口运输合同" }
                              ]
                            }
                            """)))
    @Override
    public JsonVO<List<ContractTemplateNameVO>> queryContractTemplateNames() {
        return JsonVO.success(contractTemplateService.listTemplateNames());
    }

    @GetMapping("query-list")
    @Operation(summary = "获取合同模板列表（条件+分页）",
            description = "支持关键字、创建时间范围、禁用状态筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTemplatePageResponse.class),
                    examples = @ExampleObject(name = "合同模板分页查询响应", value = """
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
                                    "templateId": 1,
                                    "templateName": "标准出口运输合同",
                                    "templateContent": "甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……",
                                    "disableFlag": 0,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<ContractTemplateVO>> queryContractTemplateList(@Valid @ParameterObject ContractTemplateQuery query) {
        try {
            return JsonVO.success(contractTemplateService.pageTemplates(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @GetMapping("query-detail")
    @Operation(summary = "获取合同模板详情", description = "根据模板编号返回模板内容，模板不存在时返回业务失败")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTemplateDetailResponse.class),
                    examples = @ExampleObject(name = "合同模板详情响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": {
                                "templateId": 1,
                                "templateName": "标准出口运输合同",
                                "templateContent": "甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……",
                                "disableFlag": 0
                              }
                            }
                            """)))
    @Override
    public JsonVO<ContractTemplateDTO> queryContractTemplateDetail(
            @Parameter(description = "合同模板编号", required = true, example = "1")
            @RequestParam("id") @NotNull(message = "合同模板编号不能为空") @Positive(message = "合同模板编号必须大于0") Long id) {
        try {
            ContractTemplateDTO detail = contractTemplateService.getTemplateDetail(id);
            if (detail == null) {
                return JsonVO.fail("合同模板不存在");
            }
            return JsonVO.success(detail);
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-contract-template")
    @Operation(summary = "新增合同模板", description = "模板名称与模板内容必填，模板内容支持变量占位符")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增合同模板请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增合同模板请求", value = """
                            {
                              "templateName": "标准出口运输合同",
                              "templateContent": "甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……",
                              "disableFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTemplateIdResponse.class),
                    examples = @ExampleObject(name = "新增合同模板响应",
                            value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addContractTemplate(@Valid @RequestBody ContractTemplateAddDTO dto) {
        try {
            Long id = contractTemplateService.addTemplate(dto);
            if (id == null) {
                return JsonVO.fail("插入模板失败");
            }
            return JsonVO.success(id);
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PutMapping("modify-contract-template")
    @Operation(summary = "修改合同模板", description = "根据 templateId 更新模板名称、内容与禁用状态")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改合同模板请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改合同模板请求", value = """
                            {
                              "templateId": 1,
                              "templateName": "标准出口运输合同",
                              "templateContent": "甲方：{{companyName}}；乙方：{{carrierName}}；运输条款……",
                              "disableFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTemplateIdResponse.class),
                    examples = @ExampleObject(name = "修改合同模板响应",
                            value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyContractTemplate(@Valid @RequestBody ContractTemplateDTO dto) {
        if (dto.getTemplateId() == null) {
            return JsonVO.fail("修改失败：缺少模板编号");
        }
        try {
            if (!contractTemplateService.modifyTemplate(dto)) {
                return JsonVO.fail("修改失败");
            }
            return JsonVO.success(dto.getTemplateId());
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @DeleteMapping("remove-contract-template")
    @Operation(summary = "删除合同模板", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTemplateRemoveResponse.class),
                    examples = @ExampleObject(name = "删除合同模板响应",
                            value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeContractTemplate(
            @Parameter(description = "要删除的合同模板编号", required = true, example = "[1,2]")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(contractTemplateService.removeTemplates(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的合同模板名称列表响应结构。
     */
    public static class ContractTemplateNameListResponse extends JsonVO<List<ContractTemplateNameVO>> {
    }

    /**
     * Knife4j 使用的合同模板分页响应结构。
     */
    public static class ContractTemplatePageResponse extends JsonVO<PageDTO<ContractTemplateVO>> {
    }

    /**
     * Knife4j 使用的合同模板详情响应结构。
     */
    public static class ContractTemplateDetailResponse extends JsonVO<ContractTemplateDTO> {
    }

    /**
     * Knife4j 使用的合同模板编号响应结构。
     */
    public static class ContractTemplateIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class ContractTemplateRemoveResponse extends JsonVO<List<Long>> {
    }
}
