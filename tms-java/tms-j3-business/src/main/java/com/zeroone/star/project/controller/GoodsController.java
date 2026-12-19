package com.zeroone.star.project.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsAddDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsDTO;
import com.zeroone.star.project.j3.goods.GoodsApis;
import com.zeroone.star.project.query.j3.goods.GoodsQuery;
import com.zeroone.star.project.service.IGoodsService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.goods.GoodsVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import java.util.List;

/**
 * <p>
 * 描述：货物前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @version 1.0.0
 */
@Validated
@RequiredArgsConstructor
@RestController
@Tag(name = "货物管理", description = "业务资料 - 货物管理")
@RequestMapping("/goods")
public class GoodsController implements GoodsApis {

    private final IGoodsService goodsService;

    @GetMapping("query-list")
    @Operation(summary = "获取货物列表（条件+分页）", description = "支持关键字、创建时间范围筛选，分页参数 pageIndex/pageSize 默认 1/10")
    @ApiResponse(responseCode = "200", description = "查询成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = GoodsPageResponse.class),
                    examples = @ExampleObject(name = "货物分页查询响应", value = """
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
                                    "goodsId": 1,
                                    "goodsName": "家用电器",
                                    "goodsType": "普货",
                                    "sort": 0,
                                    "createUserName": "张明",
                                    "createTime": "2026-11-20 10:00:00"
                                  }
                                ]
                              }
                            }
                            """)))
    @Override
    public JsonVO<PageDTO<GoodsVO>> queryGoodsList(@Valid @ParameterObject GoodsQuery query) {
        try {
            return JsonVO.success(goodsService.queryGoodsList(query));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PostMapping("add-goods")
    @Operation(summary = "新增货物", description = "货物名称与货物类型必填")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "新增货物请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "新增货物请求", value = """
                            {
                              "goodsName": "家用电器",
                              "goodsType": "普货",
                              "sort": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "新增成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = GoodsIdResponse.class),
                    examples = @ExampleObject(name = "新增货物响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> addGoods(@Valid @RequestBody GoodsAddDTO dto) {
        try {
            Long id = goodsService.addGoods(dto);
            if (id == null) {
                return JsonVO.fail("新增货物失败");
            }
            return JsonVO.success(id);
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @PutMapping("modify-goods")
    @Operation(summary = "修改货物", description = "根据goodsId更新货物信息，货物名称与货物类型必填")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(required = true, description = "修改货物请求参数",
            content = @Content(mediaType = "application/json",
                    examples = @ExampleObject(name = "修改货物请求", value = """
                            {
                              "goodsId": 1,
                              "goodsName": "家用电器",
                              "goodsType": "普货",
                              "sort": 0
                            }
                            """)))
    @ApiResponse(responseCode = "200", description = "修改成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = GoodsIdResponse.class),
                    examples = @ExampleObject(name = "修改货物响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":1}")))
    @Override
    public JsonVO<Long> modifyGoods(@Valid @RequestBody GoodsDTO dto) {
        try {
            return JsonVO.success(goodsService.modifyGoods(dto));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    @DeleteMapping("remove-goods")
    @Operation(summary = "删除货物", description = "支持批量删除")
    @ApiResponse(responseCode = "200", description = "删除成功", useReturnTypeSchema = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = GoodsRemoveResponse.class),
                    examples = @ExampleObject(name = "删除货物响应", value = "{\"code\":10000,\"message\":\"操作成功\",\"data\":[1,2]}")))
    @Override
    public JsonVO<List<Long>> removeGoods(
            @Parameter(description = "要删除的货物编号", required = true, example = "[1,2]")
            @RequestParam("ids") List<Long> ids) {
        try {
            return JsonVO.success(goodsService.removeGoods(ids));
        } catch (IllegalArgumentException | IllegalStateException e) {
            return JsonVO.fail(e.getMessage());
        }
    }

    /**
     * Knife4j 使用的货物分页响应结构。
     */
    public static class GoodsPageResponse extends JsonVO<PageDTO<GoodsVO>> {
    }

    /**
     * Knife4j 使用的货物编号响应结构。
     */
    public static class GoodsIdResponse extends JsonVO<Long> {
    }

    /**
     * Knife4j 使用的批量删除响应结构。
     */
    public static class GoodsRemoveResponse extends JsonVO<List<Long>> {
    }
}
