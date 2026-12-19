package com.zeroone.star.oilcard.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.oilcard.entity.TEtc;
import com.zeroone.star.project.query.j7.oil.etcm.EtcmQuery;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmVO;
import org.apache.ibatis.annotations.Param;
import org.mapstruct.Mapper;

/**
 * <p>
 * ETC表 Mapper 接口
 * </p>
 *
 * @author hahaha
 * @since 2026-11-21
 */
public interface TEtcMapper extends BaseMapper<TEtc> {

    Page<EtcmVO> queryByPage(Page<TEtc> page, @Param("queryForm") EtcmQuery queryForm);
}
