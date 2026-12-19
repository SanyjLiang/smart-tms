package com.zeroone.star.project.controller;

import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j3.contracttype.ContractTypeApis;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import com.zeroone.star.project.service.IContractTypeService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeNameVO;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.beans.TypeMismatchException;
import org.springframework.http.HttpStatus;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.validation.BindException;
import org.springframework.validation.FieldError;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.ServletRequestBindingException;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.ResponseStatus;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：合同类型前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@Validated
@RestController
@RequiredArgsConstructor
@Slf4j
@Tag(name = "合同类型", description = "业务资料 - 合同类型管理")
@RequestMapping("/contract-type")
public class ContractTypeController implements ContractTypeApis {

    private final IContractTypeService contractTypeService;

    /**
     * 获取合同类型名称列表
     * @return 合同类型名称列表
     */
    @GetMapping("query-names")
    @Operation(summary = "获取合同类型名称列表", description = "供下游表单下拉选择使用，只返回编号和名称")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTypeNameListResponse.class),
                    examples = @ExampleObject(name = "合同类型名称列表响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": [
                                {
                                  "contractTypeId": 1,
                                  "name": "集装箱运输合同"
                                }
                              ]
                            }
                            """)))
    @Override
    public JsonVO<List<ContractTypeNameVO>> queryContractTypeNames() {
        return JsonVO.success(
                contractTypeService.listContractTypeNames()
        );
    }

    /**
     * 获取合同类型列表（条件+分页）
     * @param query 查询条件
     * @return 合同类型列表
     */
    @GetMapping("query-list")
    @Operation(summary = "获取合同类型列表（条件+分页）", description = "支持关键字、创建时间范围与合同模板类型筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTypePageResponse.class),
                    examples = @ExampleObject(name = "合同类型分页查询响应", value = """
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
                                    "contractTypeId": 1,
                                    "name": "集装箱运输合同",
                                    "seq": 1,
                                    "remark": "集装箱进出口运输",
                                    "templateId": 1,
                                    "templateType": 10,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<ContractTypeVO>> queryContractTypeList(
            @Valid @ParameterObject ContractTypeQuery query) {

        // 1. 校验创建时间范围
        if (query.getCreateTimeBegin() != null
                && query.getCreateTimeEnd() != null
                && query.getCreateTimeBegin()
                .isAfter(query.getCreateTimeEnd())) {
            return JsonVO.fail("开始日期不能晚于结束日期");
        }

        // 2. 校验合同模板类型
        Integer templateType = query.getTemplateType();

        if (templateType != null
                && templateType != 1
                && templateType != 5
                && templateType != 10) {
            return JsonVO.fail("合同模板类型不合法");
        }

        // 3. 调用Service执行分页查询
        IPage<ContractTypeVO> page =
                contractTypeService.listContractTypes(query);

        // 4. 转换为项目统一分页对象
        PageDTO<ContractTypeVO> pageDTO = new PageDTO<>(
                page.getCurrent(),
                page.getSize(),
                page.getTotal(),
                page.getPages(),
                page.getRecords()
        );

        // 5. 返回查询结果
        return JsonVO.success(pageDTO);
    }

    /**
     * 新增合同类型
     * @param dto 新增合同类型请求参数
     * @return 新增合同类型的编号
     */
    @PostMapping("add-contract-type")
    @Operation(summary = "新增合同类型", description = "项目名称与排序必填，合同模板类型取 1/5/10")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增合同类型请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增合同类型请求", value = """
                            {
                              "name": "集装箱运输合同",
                              "seq": 1,
                              "remark": "集装箱进出口运输",
                              "templateId": 1,
                              "templateType": 10
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTypeIdResponse.class),
                    examples = @ExampleObject(name = "新增合同类型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addContractType(
            @Valid @RequestBody ContractTypeAddDTO dto) {

        try {
            Long id = contractTypeService.saveContractType(dto);

            return JsonVO.success(id);

        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * 修改合同类型
     * @param dto 修改合同类型请求参数
     * @return 修改合同类型的编号
     */
    @PutMapping("modify-contract-type")
    @Operation(summary = "修改合同类型", description = "根据contractTypeId更新合同类型信息，项目名称与排序必填，合同模板类型取 1/5/10")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改合同类型请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改合同类型请求", value = """
                            {
                              "contractTypeId": 1,
                              "name": "集装箱运输合同",
                              "seq": 1,
                              "remark": "集装箱进出口运输",
                              "templateId": 1,
                              "templateType": 10
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTypeIdResponse.class),
                    examples = @ExampleObject(name = "修改合同类型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyContractType(
            @Valid @RequestBody ContractTypeDTO dto) {

        try {
            Long id = contractTypeService.updateContractType(dto);

            return JsonVO.success(id);

        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * 删除合同类型
     * @param ids 要删除的合同类型编号
     * @return 删除合同类型的编号
     */
    @DeleteMapping("remove-contract-type")
    @Operation(summary = "删除合同类型", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = ContractTypeRemoveResponse.class),
                    examples = @ExampleObject(name = "删除合同类型响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeContractType(
            @Parameter(
                    description = "要删除的合同类型编号",
                    required = true,
                    example = "[1,2]"
            )
            @RequestParam("ids") List<Long> ids) {

        try {
            List<Long> result =
                    contractTypeService.removeContractType(ids);

            return JsonVO.success(result);

        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @ExceptionHandler(BindException.class)
    @ResponseStatus(HttpStatus.BAD_REQUEST)
    public JsonVO<Void> handleValidationFailure(BindException exception) {
        FieldError error = exception.getFieldError();
        if (error == null) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
        }
        String reason = error.isBindingFailure() ? "格式不正确" : error.getDefaultMessage();
        String message = "[" + error.getField() + "]" + reason;
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), message);
    }

    @ExceptionHandler({ServletRequestBindingException.class, TypeMismatchException.class,
            HttpMessageNotReadableException.class})
    @ResponseStatus(HttpStatus.BAD_REQUEST)
    public JsonVO<Void> handleInvalidRequest() {
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
    }

    @ExceptionHandler(RuntimeException.class)
    @ResponseStatus(HttpStatus.INTERNAL_SERVER_ERROR)
    public JsonVO<Void> handleUnexpectedFailure(RuntimeException exception) {
        log.error("处理合同类型请求失败", exception);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR);
    }

    /**
     * Knife4j 使用的合同类型名称列表响应结构。
     */
    public static class ContractTypeNameListResponse extends JsonVO<List<ContractTypeNameVO>> {
    }

    /**
     * Knife4j 使用的合同类型分页响应结构。
     */
    public static class ContractTypePageResponse extends JsonVO<PageDTO<ContractTypeVO>> {
    }

    /**
     * Knife4j 使用的合同类型编号响应结构。
     */
    public static class ContractTypeIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class ContractTypeRemoveResponse extends JsonVO<List<Long>> {
    }
}
