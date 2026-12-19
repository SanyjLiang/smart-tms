package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.yard.YardNameVO;
import com.zeroone.star.project.dto.j3.yard.YardAddDTO;
import com.zeroone.star.project.dto.j3.yard.YardDTO;
import com.zeroone.star.project.j3.yard.YardApis;
import com.zeroone.star.project.query.j3.yard.YardQuery;
import com.zeroone.star.project.service.IYardService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.yard.YardVO;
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
 * 描述：堆场前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@Validated
@RestController
@Tag(name = "堆场", description = "业务资料 - 堆场管理")
@RequestMapping("/yard")
public class YardController implements YardApis {

    @Resource
    private IYardService yardService;

    @GetMapping("query-names")
    @Operation(summary = "获取堆场名称列表", description = "供下游表单下拉选择使用，返回编号、名称和堆场编号")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = YardNameListResponse.class),
                    examples = @ExampleObject(name = "堆场名称列表响应", value = """
                            {
                              "code": 10000,
                              "message": "操作成功",
                              "data": [
                                {
                                  "yardId": 1001,
                                  "yardName": "上海洋山堆场",
                                  "yardCode": "YARD-SH-01"
                                }
                              ]
                            }
                            """)))
    @Override
    public JsonVO<List<YardNameVO>> queryYardNames() {
        return JsonVO.success(yardService.listNames());
    }

    @GetMapping("query-list")
    @Operation(summary = "获取堆场列表（条件+分页）", description = "支持关键字、创建时间范围、禁用状态筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = YardPageResponse.class),
                    examples = @ExampleObject(name = "堆场分页查询响应", value = """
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
                                    "yardId": 1001,
                                    "yardName": "上海洋山堆场",
                                    "yardCode": "YARD-SH-01",
                                    "province": "310000",
                                    "provinceName": "上海市",
                                    "city": "310100",
                                    "cityName": "上海市",
                                    "district": "310115",
                                    "districtName": "浦东新区",
                                    "address": "洋山深水港物流园区1号",
                                    "contact": "赵磊",
                                    "contactPhone": "021-58885678",
                                    "disabledFlag": 0,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<YardVO>> queryYardList(@Valid @ParameterObject YardQuery query) {
        try {
            return JsonVO.success(yardService.pageList(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-yard")
    @Operation(summary = "新增堆场", description = "堆场名称与编号必填，省市区与联系人信息必填")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增堆场请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增堆场请求", value = """
                            {
                              "yardName": "上海洋山堆场",
                              "yardCode": "YARD-SH-01",
                              "province": "310000",
                              "provinceName": "上海市",
                              "city": "310100",
                              "cityName": "上海市",
                              "district": "310115",
                              "districtName": "浦东新区",
                              "address": "洋山深水港物流园区1号",
                              "contact": "赵磊",
                              "contactPhone": "021-58885678",
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = YardIdResponse.class),
                    examples = @ExampleObject(name = "新增堆场响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addYard(@Valid @RequestBody YardAddDTO dto) {
        try {
            return JsonVO.success(yardService.addYard(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PutMapping("modify-yard")
    @Operation(summary = "修改堆场", description = "根据yardId更新堆场信息")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改堆场请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改堆场请求", value = """
                            {
                              "yardId": 1,
                              "yardName": "上海洋山堆场",
                              "yardCode": "YARD-SH-01",
                              "province": "310000",
                              "provinceName": "上海市",
                              "city": "310100",
                              "cityName": "上海市",
                              "district": "310115",
                              "districtName": "浦东新区",
                              "address": "洋山深水港物流园区1号",
                              "contact": "赵磊",
                              "contactPhone": "021-58885678",
                              "disabledFlag": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = YardIdResponse.class),
                    examples = @ExampleObject(name = "修改堆场响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyYard(@Valid @RequestBody YardDTO dto) {
        try {
            return JsonVO.success(yardService.modifyYard(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @DeleteMapping("remove-yard")
    @Operation(summary = "删除堆场", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = YardRemoveResponse.class),
                    examples = @ExampleObject(name = "删除堆场响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeYard(
            @Parameter(description = "要删除的堆场编号", required = true, example = "[1,2]")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(yardService.removeYards(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的堆场名称列表响应结构。
     */
    public static class YardNameListResponse extends JsonVO<List<YardNameVO>> {
    }

    /**
     * Knife4j 使用的堆场分页响应结构。
     */
    public static class YardPageResponse extends JsonVO<PageDTO<YardVO>> {
    }

    /**
     * Knife4j 使用的堆场编号响应结构。
     */
    public static class YardIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class YardRemoveResponse extends JsonVO<List<Long>> {
    }
}
