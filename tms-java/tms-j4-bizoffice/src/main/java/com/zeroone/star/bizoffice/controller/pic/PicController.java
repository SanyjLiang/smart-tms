package com.zeroone.star.bizoffice.controller.pic;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.pic.IPicService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicEnableDTO;
import com.zeroone.star.project.j4.bizoffice.pic.PicApis;
import com.zeroone.star.project.query.j4.bizoffice.pic.PicPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.pic.PicVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：APP轮播图片管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@RestController
@RequestMapping("/pic")
@Tag(name = "APP轮播", description = "APP 首页轮播图片的查询、新增、修改与启停用接口")
public class PicController implements PicApis {

    @Resource
    private IPicService picService;

    @Operation(summary = "获取轮播列表（条件+分页）",
            description = "按投放类型与图片标题关键词分页查询轮播图片，返回图片标题、链接key、排序、有效时间区间与启用状态")
    @GetMapping("/query-pic-page")
    @Override
    public JsonVO<PageDTO<PicVO>> queryPicPage(@Validated PicPageQuery query) {
        return JsonVO.success(picService.queryPicPage(query));
    }

    @Operation(summary = "添加轮播",
            description = "新增一张轮播图片：投放类型、图片标题、图片链接key 必填；排序号不传默认 0；"
                    + "有效时间区间不传默认当前时间至当前时间起一个月后（到点自动上下线）；"
                    + "新建记录默认启用，启停用改由启用/禁用接口控制；返回新增记录的主键ID")
    @OperateLog(module = "APP轮播", content = "添加轮播图片")
    @PostMapping("/add-pic")
    @Override
    public JsonVO<Long> addPic(@Validated @RequestBody PicAddDTO dto) {
        Long picId = picService.addPic(dto);
        return picId == null ? JsonVO.fail("添加轮播失败") : JsonVO.success(picId);
    }

    @Operation(summary = "修改轮播",
            description = "按主键ID修改轮播图片：投放类型、图片标题、图片链接key 必填；"
                    + "排序号与起止有效时间不传则保留原值，传了则整体替换；"
                    + "起止有效时间同时传入时，开始时间不得晚于结束时间")
    @OperateLog(module = "APP轮播", content = "修改轮播图片")
    @PutMapping("/modify-pic")
    @Override
    public JsonVO<String> modifyPic(@Validated @RequestBody PicDTO dto) {
        return picService.modifyPic(dto)
                ? JsonVO.success("修改成功")
                : JsonVO.fail("修改失败，轮播图片不存在");
    }

    @Operation(summary = "启用/禁用轮播",
            description = "按主键ID启用或禁用轮播图片：enableFlag 传 true 启用、false 禁用；禁用后 APP 端不再展示该图片")
    @OperateLog(module = "APP轮播", content = "启用或禁用轮播图片")
    @PutMapping("/modify-enable")
    @Override
    public JsonVO<String> updateEnable(@Validated @RequestBody PicEnableDTO dto) {
        String action = Boolean.TRUE.equals(dto.getEnableFlag()) ? "启用" : "禁用";
        return picService.updateEnable(dto)
                ? JsonVO.success(action + "成功")
                : JsonVO.fail(action + "失败，轮播图片不存在");
    }

}
