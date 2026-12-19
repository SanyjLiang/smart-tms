package com.zeroone.star.bizoffice.service.pic;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.pic.PicDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicEnableDTO;
import com.zeroone.star.project.query.j4.bizoffice.pic.PicPageQuery;
import com.zeroone.star.project.vo.j4.bizoffice.pic.PicVO;

/**
 * <p>
 * 描述：APP轮播图片 服务类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author BMXB
 * @version 1.0.0
 */
public interface IPicService extends IService<PicDO> {

    /**
     * 获取轮播列表（条件+分页）
     *
     * @param query 投放类型、标题关键词及分页参数
     * @return 当前企业下符合条件的轮播图片分页数据
     */
    PageDTO<PicVO> queryPicPage(PicPageQuery query);

    /**
     * 添加轮播图片
     *
     * @param dto 轮播图片新增数据
     * @return 新增记录的主键ID，新增失败返回 null
     */
    Long addPic(PicAddDTO dto);

    /**
     * 修改轮播图片
     *
     * @param dto 轮播图片修改数据
     * @return 是否修改成功，记录不存在或不属于当前企业时返回 false
     */
    boolean modifyPic(PicDTO dto);

    /**
     * 启用/禁用轮播图片
     *
     * @param dto 轮播图片ID及目标启用状态
     * @return 是否操作成功
     */
    boolean updateEnable(PicEnableDTO dto);
}
