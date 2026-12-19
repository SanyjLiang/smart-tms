package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.j2.sm.dd.DictTypeAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictTypeModifyDTO;
import com.zeroone.star.project.j2.sm.dd.DictTypeApis;
import com.zeroone.star.project.query.j2.sm.dd.DictTypeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictTypePageVO;
import com.zeroone.star.sysmanager.service.ITDictKeyService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.media.SchemaProperty;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.ModelAttribute;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：数据字典类型控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 世界
 * @version 1.0.0
 */
@RestController
@RequiredArgsConstructor
@RequestMapping("/dd")
@Tag(name = "系统设置-数据字典类型")
public class DictTypeController implements DictTypeApis {

    private final ITDictKeyService dictKeyService;

    @Override
    @GetMapping("/query-dict-type")
    @Operation(summary = "获取字典类型列表（条件+分页）", description = "按名称或编码查询，支持分页")
    @ApiResponse(responseCode = "200", description = "字典类型分页示例", content = @Content(
            mediaType = "application/json",
            schema = @Schema(type = "object", requiredProperties = {"code", "message"}),
            schemaProperties = {
                    @SchemaProperty(name = "code", schema = @Schema(
                            description = "状态码", type = "integer", format = "int32", example = "10000")),
                    @SchemaProperty(name = "message", schema = @Schema(
                            description = "提示消息", type = "string", example = "操作成功")),
                    @SchemaProperty(name = "data", schema = @Schema(
                            description = "字典类型分页数据", implementation = DictTypePageVO.class))
            },
            examples = @ExampleObject(value = """
            {
              "code": 10000,
              "message": "操作成功",
              "data": {
                "pageIndex": 1,
                "pageSize": 10,
                "total": 1,
                "pages": 1,
                "typeCount": 3,
                "rows": [
                  {"dictKeyId": 1, "keyName": "车辆类型", "keyCode": "vehicle_type", "remark": "车辆类型分类", "itemCount": 2}
                ]
              }
            }
            """)))
    public JsonVO<DictTypePageVO> queryDictType(@Valid @ParameterObject @ModelAttribute DictTypeQuery query) {
        return JsonVO.success(dictKeyService.queryDictType(query));
    }

    @Override
    @PostMapping("/add-dict-type")
    @Operation(summary = "添加字典类型", description = "新增字典类型")
    @ApiResponse(responseCode = "200", description = "新增字典类型ID示例", content = @Content(
            mediaType = "application/json",
            schema = @Schema(type = "object", requiredProperties = {"code", "message"}),
            schemaProperties = {
                    @SchemaProperty(name = "code", schema = @Schema(
                            description = "状态码", type = "integer", format = "int32", example = "10000")),
                    @SchemaProperty(name = "message", schema = @Schema(
                            description = "提示消息", type = "string", example = "操作成功")),
                    @SchemaProperty(name = "data", schema = @Schema(
                            description = "新增字典类型ID", type = "integer", format = "int64", example = "1001"))
            },
            examples = @ExampleObject(value = """
            {"code": 10000, "message": "操作成功", "data": 1001}
            """)))
    public JsonVO<Long> addDictType(@Valid @RequestBody DictTypeAddDTO dto) {
        return JsonVO.success(dictKeyService.addDictType(dto));
    }

    @Override
    @PutMapping("/modify-dict-type")
    @Operation(summary = "修改字典类型", description = "修改名称和备注，编码不可修改")
    @ApiResponse(responseCode = "200", description = "修改结果示例", content = @Content(
            mediaType = "application/json",
            schema = @Schema(type = "object", requiredProperties = {"code", "message"}),
            schemaProperties = {
                    @SchemaProperty(name = "code", schema = @Schema(
                            description = "状态码", type = "integer", format = "int32", example = "10000")),
                    @SchemaProperty(name = "message", schema = @Schema(
                            description = "提示消息", type = "string", example = "操作成功")),
                    @SchemaProperty(name = "data", schema = @Schema(
                            description = "修改是否成功", type = "boolean", example = "true"))
            },
            examples = @ExampleObject(value = """
            {"code": 10000, "message": "操作成功", "data": true}
            """)))
    public JsonVO<Boolean> modifyDictType(@Valid @RequestBody DictTypeModifyDTO dto) {
        return JsonVO.success(dictKeyService.modifyDictType(dto));
    }

    @Override
    @DeleteMapping("/remove-dict-type")
    @Operation(summary = "删除字典类型", description = "逻辑删除类型及其字典项")
    @ApiResponse(responseCode = "200", description = "删除结果示例", content = @Content(
            mediaType = "application/json",
            schema = @Schema(type = "object", requiredProperties = {"code", "message"}),
            schemaProperties = {
                    @SchemaProperty(name = "code", schema = @Schema(
                            description = "状态码", type = "integer", format = "int32", example = "10000")),
                    @SchemaProperty(name = "message", schema = @Schema(
                            description = "提示消息", type = "string", example = "操作成功")),
                    @SchemaProperty(name = "data", schema = @Schema(
                            description = "删除是否成功", type = "boolean", example = "true"))
            },
            examples = @ExampleObject(value = """
            {"code": 10000, "message": "操作成功", "data": true}
            """)))
    public JsonVO<Boolean> removeDictType(@RequestParam("dictKeyId") Long dictKeyId) {
        return JsonVO.success(dictKeyService.removeDictType(dictKeyId));
    }
}
