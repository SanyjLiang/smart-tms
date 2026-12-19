package com.zeroone.star.oilcard.service;

import com.zeroone.star.oilcard.entity.TEtc;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmAddDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmDTO;
import com.zeroone.star.project.query.j7.oil.etcm.EtcmQuery;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmVO;
import org.springframework.web.multipart.MultipartFile;

import java.io.IOException;

/**
 * <p>
 * ETC表 服务类
 * </p>
 *
 * @author hahaha
 * @since 2026-11-21
 */
public interface ITEtcService extends IService<TEtc> {
    PageDTO<EtcmVO> queryByPage(EtcmQuery query);

    Long saveTEtc(EtcmAddDTO dto);

    Long updateTEtc(EtcmDTO dto);

    String importExcel(MultipartFile file) throws IOException;
}
