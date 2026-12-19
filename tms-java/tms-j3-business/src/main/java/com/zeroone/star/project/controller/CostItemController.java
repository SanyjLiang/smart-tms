package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemAddDTO;
import com.zeroone.star.project.dto.j3.costitem.CostItemDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.CostItemBusinessException;
import com.zeroone.star.project.j3.costitem.CostItemApis;
import com.zeroone.star.project.query.j3.costitem.CostItemQuery;
import com.zeroone.star.project.service.ICostItemService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.costitem.CostItemVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.Parameters;
import io.swagger.v3.oas.annotations.enums.ParameterIn;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.ConstraintViolation;
import jakarta.validation.ConstraintViolationException;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.Positive;
import jakarta.validation.constraints.Size;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.dao.DataAccessException;
import org.springframework.http.converter.HttpMessageNotReadableException;
import org.springframework.validation.BindException;
import org.springframework.validation.FieldError;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.HttpMediaTypeException;
import org.springframework.web.bind.MissingServletRequestParameterException;
import org.springframework.web.bind.MethodArgumentNotValidException;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.ExceptionHandler;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.method.annotation.MethodArgumentTypeMismatchException;

import java.util.List;

/**
 * <p>
 * 描述：费用项目前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Sherry
 * @version 1.0.0
 */
@Validated
@RestController
@Slf4j
@RequiredArgsConstructor
@Tag(name = "费用项目", description = "费用项目条件分页查询及增删改操作")
@RequestMapping("/cost-item")
public class CostItemController implements CostItemApis {

    private final ICostItemService costItemService;

    @GetMapping("query-list")
    @Operation(summary = "获取费用项目列表（条件+分页）",
            description = "支持按项目名称、类型和分类筛选，默认查询第 1 页、每页 10 条，每页最多 100 条")
    @Parameters({
            @Parameter(name = "pageIndex", in = ParameterIn.QUERY, description = "查询页码",
                    schema = @Schema(type = "integer", format = "int64", defaultValue = "1", minimum = "1"),
                    example = "1"),
            @Parameter(name = "pageSize", in = ParameterIn.QUERY, description = "每页条数",
                    schema = @Schema(type = "integer", format = "int64", defaultValue = "10",
                            minimum = "1", maximum = "100"),
                    example = "10")
    })
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CostItemPageResponse.class),
                    examples = @ExampleObject(name = "费用项目分页查询响应", value = """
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
                                    "costItemId": 1,
                                    "name": "基础运费",
                                    "seq": 1,
                                    "type": 1,
                                    "category": 1,
                                    "remark": "正常运输的基础运费",
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<CostItemVO>> queryCostItemList(
            @Valid @ParameterObject CostItemQuery query) {
        return JsonVO.success(costItemService.queryCostItemList(query));
    }

    @PostMapping("add-cost-item")
    @Operation(summary = "新增费用项目", description = "同一类型和分类下项目名称不能重复")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true,
            description = "新增费用项目请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增费用项目请求", value = """
                            {
                              "name": "基础运费",
                              "seq": 1,
                              "type": 1,
                              "category": 1,
                              "remark": "正常运输的基础运费"
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CostItemIdResponse.class),
                    examples = @ExampleObject(name = "新增费用项目响应",
                            value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addCostItem(@Valid @RequestBody CostItemAddDTO dto) {
        return JsonVO.success(costItemService.addCostItem(dto));
    }

    @PutMapping("modify-cost-item")
    @Operation(summary = "修改费用项目",
            description = "根据费用项目编号更新名称、类型、分类、排序和备注")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true,
            description = "修改费用项目请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改费用项目请求", value = """
                            {
                              "costItemId": 1,
                              "name": "基础运费",
                              "seq": 1,
                              "type": 1,
                              "category": 1,
                              "remark": "普通货物运输基础费用"
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CostItemIdResponse.class),
                    examples = @ExampleObject(name = "修改费用项目响应",
                            value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyCostItem(@Valid @RequestBody CostItemDTO dto) {
        return JsonVO.success(costItemService.modifyCostItem(dto));
    }

    @DeleteMapping("remove-cost-item")
    @Operation(summary = "删除费用项目", description = "支持批量逻辑删除，单次最多100个")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = CostItemRemoveResponse.class),
                    examples = @ExampleObject(name = "删除费用项目响应",
                            value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeCostItem(
            @Parameter(description = "要删除的费用项目编号", example = "[1,2]")
            @NotEmpty @Size(max = 100, message = "单次最多删除100个费用项目")
            @RequestParam("ids") List<@Positive Long> ids) {
        return JsonVO.success(costItemService.removeCostItem(ids));
    }

    /**
     * 将费用项目业务异常转换为前端可识别的失败响应。
     *
     * @param exception 业务异常
     * @return 失败响应
     */
    @ExceptionHandler(CostItemBusinessException.class)
    public JsonVO<Void> handleBusinessException(CostItemBusinessException exception) {
        return JsonVO.fail(exception.getMessage());
    }

    /**
     * 处理请求体参数校验异常。
     *
     * @param exception 参数校验异常
     * @return 参数错误响应
     */
    @ExceptionHandler(MethodArgumentNotValidException.class)
    public JsonVO<Void> handleMethodArgumentNotValid(
            MethodArgumentNotValidException exception) {
        FieldError fieldError = exception.getBindingResult().getFieldError();
        String message = fieldError == null
                ? "请求参数不合法"
                : fieldMessage(fieldError.getField(), fieldError.getDefaultMessage());
        return paramsInvalid(message);
    }

    /**
     * 处理查询对象绑定校验异常。
     *
     * @param exception 参数绑定异常
     * @return 参数错误响应
     */
    @ExceptionHandler(BindException.class)
    public JsonVO<Void> handleBindException(BindException exception) {
        FieldError fieldError = exception.getBindingResult().getFieldError();
        String message = fieldError == null
                ? "请求参数不合法"
                : fieldMessage(fieldError.getField(), fieldError.getDefaultMessage());
        return paramsInvalid(message);
    }

    /**
     * 处理方法参数校验异常。
     *
     * @param exception 参数校验异常
     * @return 参数错误响应
     */
    @ExceptionHandler(ConstraintViolationException.class)
    public JsonVO<Void> handleConstraintViolation(ConstraintViolationException exception) {
        ConstraintViolation<?> violation = exception.getConstraintViolations()
                .stream()
                .findFirst()
                .orElse(null);
        if (violation == null) {
            return paramsInvalid("请求参数不合法");
        }
        String field = violation.getPropertyPath().toString();
        int separatorIndex = field.lastIndexOf('.');
        if (separatorIndex >= 0) {
            field = field.substring(separatorIndex + 1);
        }
        return paramsInvalid(fieldMessage(field, violation.getMessage()));
    }

    /**
     * 处理缺失请求参数异常。
     *
     * @param exception 缺失参数异常
     * @return 参数错误响应
     */
    @ExceptionHandler(MissingServletRequestParameterException.class)
    public JsonVO<Void> handleMissingParameter(
            MissingServletRequestParameterException exception) {
        return paramsInvalid(fieldMessage(exception.getParameterName(), "参数值缺失"));
    }

    /**
     * 处理查询参数类型转换异常。
     *
     * @param exception 类型转换异常
     * @return 参数错误响应
     */
    @ExceptionHandler(MethodArgumentTypeMismatchException.class)
    public JsonVO<Void> handleTypeMismatch(MethodArgumentTypeMismatchException exception) {
        return paramsInvalid(fieldMessage(exception.getName(), "参数类型错误"));
    }

    /**
     * 处理无法解析的请求体。
     *
     * @param exception 请求体解析异常
     * @return 参数错误响应
     */
    @ExceptionHandler({
            HttpMessageNotReadableException.class,
            HttpMediaTypeException.class
    })
    public JsonVO<Void> handleUnreadableRequest(Exception exception) {
        log.debug("费用项目请求体解析失败", exception);
        return paramsInvalid("JSON请求体格式错误");
    }

    /**
     * 处理费用项目数据访问异常，避免向前端暴露数据库细节。
     *
     * @param exception 数据访问异常
     * @return 服务错误响应
     */
    @ExceptionHandler(DataAccessException.class)
    public JsonVO<Void> handleDataAccessException(DataAccessException exception) {
        log.error("费用项目数据访问异常", exception);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR);
    }

    /**
     * 处理未预期的运行时异常，避免向前端暴露内部错误细节。
     *
     * @param exception 未预期异常
     * @return 服务错误响应
     */
    @ExceptionHandler(Exception.class)
    public JsonVO<Void> handleUnexpectedException(Exception exception) {
        log.error("费用项目接口处理异常", exception);
        return JsonVO.create(null, ResultStatus.SERVER_ERROR);
    }

    private JsonVO<Void> paramsInvalid(String message) {
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), message);
    }

    private String fieldMessage(String field, String message) {
        return "[" + field + "]" + (message == null ? "参数不合法" : message);
    }

    /**
     * Knife4j 使用的费用项目分页响应结构。
     */
    public static class CostItemPageResponse extends JsonVO<PageDTO<CostItemVO>> {
    }

    /**
     * Knife4j 使用的费用项目编号响应结构。
     */
    public static class CostItemIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class CostItemRemoveResponse extends JsonVO<List<Long>> {
    }
}
