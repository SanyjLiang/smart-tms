package com.zeroone.star.bizoffice.service.pic.impl;

import com.zeroone.star.bizoffice.entity.pic.PicDO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicAddDTO;
import com.zeroone.star.project.vo.j4.bizoffice.pic.PicVO;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Component;

/**
 * <p>
 * 描述：APP轮播图片 DTO/DO/VO 转换组件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 年年年年
 * @version 1.0.0
 */
@Component
public class MsPicMapper {

    /**
     * PicAddDTO 对象转换为 PicDO 对象（传输对象 -> 实体）
     *
     * @param dto 轮播图片新增数据
     * @return 转换后的实体，入参为空时返回 null
     */
    public PicDO picAddDtoToPicDO(PicAddDTO dto) {
        if (dto == null) {
            return null;
        }
        PicDO pic = new PicDO();
        BeanUtils.copyProperties(dto, pic);
        return pic;
    }

    /**
     * PicDO 对象转换为 PicVO 对象（实体 -> 显示对象）
     * <p>enableFlag 表里存的是 tinyint，对外统一转成 Boolean</p>
     *
     * @param pic 轮播图片实体
     * @return 转换后的显示对象，入参为空时返回 null
     */
    public PicVO picDOToPicVO(PicDO pic) {
        if (pic == null) {
            return null;
        }
        PicVO vo = new PicVO();
        vo.setPicId(pic.getPicId());
        vo.setType(pic.getType());
        vo.setTitle(pic.getTitle());
        vo.setRemark(pic.getRemark());
        vo.setImgKey(pic.getImgKey());
        vo.setEnableFlag(pic.getEnableFlag() != null && pic.getEnableFlag() != 0);
        vo.setSeq(pic.getSeq());
        vo.setStartTime(pic.getStartTime());
        vo.setEndTime(pic.getEndTime());
        vo.setCreateTime(pic.getCreateTime());
        vo.setCreateUserName(pic.getCreateUserName());
        return vo;
    }
}
