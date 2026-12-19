package com.zeroone.star.project.j4.bizoffice.pic;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicEnableDTO;
import com.zeroone.star.project.query.j4.bizoffice.pic.PicPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.pic.PicVO;

/**
 * <p>
 * 描述：APP轮播图片管理接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 01星球
 * @version 1.0.0
 */
public interface PicApis {

    /**
     * 获取轮播列表（条件+分页）
     * <p>按投放类型与图片标题关键词分页查询，返回图片标题、链接key、排序、有效时间区间与启用状态</p>
     * @param query 投放类型、标题关键词及分页参数
     * @return 分页后的轮播图片列表
     */
    JsonVO<PageDTO<PicVO>> queryPicPage(PicPageQuery query);


    /**
     * 添加轮播
     * <p>新增一张轮播图片：投放类型、图片标题、图片链接key 必填；排序号不传默认 0；
     * 有效时间区间不传默认当前时间至当前时间起一个月后（到点自动上下线）；
     * 新建记录默认启用（enableFlag=1），启停用改由启用/禁用接口控制；返回新增记录的主键ID</p>
     * @param dto 轮播图片新增数据
     * @return 操作结果
     */
    JsonVO<Long> addPic(PicAddDTO dto);

    /**
     * 修改轮播
     * <p>按主键ID修改轮播图片：投放类型、图片标题、图片链接key 必填；
     * 排序号与起止有效时间不传则保留原值，传了则整体替换；
     * 起止有效时间同时传入时，开始时间不得晚于结束时间</p>
     * @param dto 轮播图片修改数据
     * @return 操作结果
     */
    JsonVO<String> modifyPic(PicDTO dto);

    /**
     * 启用/禁用轮播
     * <p>按主键ID启用或禁用轮播图片：enableFlag 传 true 启用、false 禁用；禁用后 APP 端不再展示该图片</p>
     * @param dto 轮播图片ID及目标启用状态
     * @return 操作结果
     */
    JsonVO<String> updateEnable(PicEnableDTO dto);

}
